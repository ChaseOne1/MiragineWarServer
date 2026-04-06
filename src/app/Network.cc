#include "Network.hh"
#include "MWProtocol/MessageIdentifiers.hh"
#include "utility/ScriptManager.hh"
#include "Settings.hh"
#include "slikenet/sleep.h"
#include "utility/MsgPack.hh"
#include "Worker.hh"

using namespace SLNet;
using namespace app;
using utility::ScriptManager;

Network::Network()
    : m_services(ScriptManager::GetInstance().state().script(R"(return require("service"))"))
{
    const auto& settings = Settings::GetSettings().at_path("Socket").as_table();

    m_workers.emplace_front();

    SocketDescriptor serversd {
        static_cast<unsigned short>(settings->at("port").value_or(8241)),
        settings->at("addr").value_or(static_cast<const char*>(nullptr))
    };

    const unsigned short max_connections = settings->at("max_connections").value_or(50u);
    if (const StartupResult result = m_rakpeer->Startup(max_connections, &serversd, 1); result)
        LOGE("Failed to starup due to: {}", static_cast<unsigned>(result));
    m_rakpeer->SetMaximumIncomingConnections(max_connections);
    LOGI("Waiting for connections...");

    sol::table network = ScriptManager::GetInstance().state().script(R"(return require("builtin.network"))");
    network["call"] = LuaRpcCall;
    network["subscribe"] = [this](lua_Integer mid, sol::protected_function callback)
        -> lua_Integer { return Subscribe(mid, callback); };
    network["unsubscribe"] = [this](lua_Integer mid, std::uint32_t sid) { return Unsubscribe(mid, sid); };
    network["create_game"] = [](sol::string_view guid1, sol::string_view guid2) {
        RakNetGUID g1, g2;
        g1.FromString(guid1.data());
        g2.FromString(guid2.data());
        GetInstance().CreateGame(g1, g2);
    };

    InboundPacket::RegisterToLua(ScriptManager::GetInstance().state());
}

Network::~Network()
{
    m_rakpeer->Shutdown(1000);
    RakPeerInterface::DestroyInstance(m_rakpeer);
}

void Network::Tick()
{
    std::pair<SLNet::RakNetGUID, SLNet::RakNetGUID> players;
    while (m_finished_games.Dequeue(players)) {
        m_belongsto.erase(players.first);
        m_belongsto.erase(players.second);
    }

    Packet* packet = nullptr;

    for (packet = m_rakpeer->Receive(); packet; packet = m_rakpeer->Receive()) {
        const InboundPacket ipacket { packet };

        auto schedule = m_belongsto.find(ipacket.GetGUID());
        if (schedule == m_belongsto.end()) {
            LOGD("Receive packet id: {} from {}", ipacket.GetMessageID(), ipacket.GetGUID().g);
        } else {
            schedule->second->Enqueue(ipacket);
        }

        switch (ipacket.GetMessageID()) {
        case ID_NEW_INCOMING_CONNECTION:
            LOGI("New incoming connection: {}, GUID:{}",
                packet->systemAddress.ToString(), packet->guid.ToString());
            break;
        case ID_DISCONNECTION_NOTIFICATION:
            LOGI("Connection disconnected: {}", packet->systemAddress.ToString());
            break;
        case ID_CONNECTION_LOST:
            LOGI("Connection lost: {}", packet->systemAddress.ToString());
            break;
        case proto::MessageID::ID_MESSAGE_ECHO:
            m_rakpeer->Send(reinterpret_cast<const char*>(packet->data), packet->length,
                PacketPriority::IMMEDIATE_PRIORITY, PacketReliability::RELIABLE,
                0, packet->systemAddress, false);
            break;
        case proto::ID_RPC_CALL:
            if (schedule == m_belongsto.end()) HandleRpcCall(ipacket);
            break;
        default:
            LOGI("Unhandled message id: {}", ipacket.GetMessageID());
            break;
        }

        m_message_handlers.Publish(ipacket.GetMessageID(), ipacket);
    }

    RakSleep(1);
}

void Network::LuaRpcCall(lua_Integer service_id, lua_Integer interface_id,
        PacketPriority priority, PacketReliability reliability, uint8_t channel, sol::string_view guid_str,
        sol::variadic_args args)
{
    std::string data(1, proto::MessageID::ID_RPC_CALL);
    utility::mp::encode::integer(data, service_id);
    utility::mp::encode::integer(data, interface_id);
    utility::mp::pack(data, args);
    RakNetGUID guid;
    guid.FromString(guid_str.data());
    GetInstance().GetRakPeerInterface()->Send(data.data(), data.size(),
        priority, reliability, channel, guid, false);
}

void Network::HandleRpcCall(const InboundPacket& packet)
{
    std::string_view payload = packet.GetPayload();
    const lua_Integer service_id = utility::mp::decode::integer(payload);
    const lua_Integer interface_id = utility::mp::decode::integer(payload);

    const sol::table service_mapping = GetInstance().m_services["mapping"].get<sol::table>();
    sol::optional<sol::table> service = service_mapping.get<sol::optional<sol::table>>(service_id);
    if (!service) {
        LOGW("The service of RPC({}:{}) has not been setup",
            service_id, interface_id);
        return;
    }

    const sol::optional<sol::string_view> interface_name
        = service->traverse_get<sol::optional<sol::string_view>>("mapping", interface_id);
    if (!interface_name) {
        LOGW("No such interface name matches of RPC({}:{})",
            service_id, interface_id);
        return;
    }

    // fuck mircosoft, the "interface" has already been aliased in windows.h
    const sol::optional<sol::protected_function> interfc
        = service->traverse_get<sol::optional<sol::protected_function>>("server", *interface_name);
    if (!interfc) {
        LOGW("No such interface definition matches the RPC({}:{})",
            service_id, interface_id);
        return;
    }

    const std::string guid(packet.GetGUID().ToString());
    service->traverse_set(sol::override_value, "client", "guid", guid);
    const sol::protected_function_result result
        = (*interfc)(sol::as_args(utility::mp::unpack(payload, ScriptManager::GetInstance().state())));
    service->traverse_set(sol::override_value, "client", "guid", sol::nil);

    if (!result.valid()) {
        LOGE("Error occurred: status code {}, reason {}",
            static_cast<std::size_t>(result.status()), result.get<sol::error>().what());
    }
}

void Network::CreateGame(RakNetGUID player1, RakNetGUID player2)
{
    // TODO: load balancing
    m_workers.front().Enqueue(player1, player2);
    m_belongsto.emplace(player1, m_workers.begin());
    m_belongsto.emplace(player2, m_workers.begin());
}
