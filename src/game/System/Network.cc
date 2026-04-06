#include "Network.hh"
#include "MWProtocol/MessageIdentifiers.hh"
#include "app/Network.hh"
#include "utility/MsgPack.hh"

using namespace game::sys;
using app::InboundPacket;

Network::Network(SLNet::RakNetGUID player1, SLNet::RakNetGUID player2, sol::environment& env)
    : m_player1(player1)
    , m_player2(player2)
    , m_env(env)
    , m_services(sol::state_view(env.lua_state()).script(R"(return require("service"))", env))
{
    sol::state_view state(env.lua_state());
    sol::table network = state.script(R"(return require("builtin.network"))", env);
    network["call"] = LuaRpcCall;
    network["subscribe"] = [this](lua_Integer mid, sol::protected_function callback) -> lua_Integer { return Subscribe(mid, callback); };
    network["unsubscribe"] = [this](lua_Integer mid, lua_Integer sid) { return Unsubscribe(mid, sid); };

    InboundPacket::RegisterToLua(env);
}

void Network::Tick()
{
    for (const InboundPacket& packet : m_packets) {
        LOGD("Receive packet id: {} from {}", packet.GetMessageID(), packet.GetGUID().g);
        switch (packet.GetMessageID()) {
        case ID_DISCONNECTION_NOTIFICATION:
            LOGI("Player {} disconnected", packet.GetGUID().g);
            break;
        case ID_CONNECTION_LOST:
            LOGI("Player {} lost", packet.GetGUID().g);
            break;
        case proto::ID_RPC_CALL:
            HandleRpcCall(packet);
            break;
        default:
            LOGD("Unhandled message id: {} from {}", packet.GetMessageID(), packet.GetGUID().g);
            break;
        }
        m_subscribers.Publish(packet.GetMessageID(), packet);
    }

    m_packets.clear();
}

void Network::Send(const SLNet::BitStream* bitStream,
    PacketPriority priority, PacketReliability reliability,
    char orderingChannel, bool broadcast, const SLNet::AddressOrGUID systemIdentifier)
{
    using app::Network;
    SLNet::RakPeerInterface* peer = Network::GetRakPeerInterface();
    if (broadcast) {
        peer->Send(bitStream, priority, reliability, orderingChannel, m_player1, false);
        peer->Send(bitStream, priority, reliability, orderingChannel, m_player2, false);
    } else {
        peer->Send(bitStream, priority, reliability, orderingChannel, systemIdentifier, false);
    }
}

void Network::LuaRpcCall(lua_Integer service_id, lua_Integer interface_id,
    PacketPriority priority, PacketReliability reliability, uint8_t channel, sol::string_view guid_str,
    sol::variadic_args args)
{
    std::string data(1, proto::MessageID::ID_RPC_CALL);
    utility::mp::encode::integer(data, service_id);
    utility::mp::encode::integer(data, interface_id);
    utility::mp::pack(data, args);
    SLNet::RakNetGUID guid;
    guid.FromString(guid_str.data());
    app::Network::GetInstance().GetRakPeerInterface()->Send(data.data(), data.size(),
        priority, reliability, channel, guid, false);
}

void Network::HandleRpcCall(const InboundPacket& packet)
{
    std::string_view payload = packet.GetPayload();
    const lua_Integer service_id = utility::mp::decode::integer(payload);
    const lua_Integer interface_id = utility::mp::decode::integer(payload);

    const sol::table service_mapping = m_services["mapping"].get<sol::table>();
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
    // sol::state_view state { m_env.lua_state() };
    const sol::protected_function_result result
        = (*interfc)(sol::as_args(utility::mp::unpack(payload, m_env.lua_state())));
    service->traverse_set(sol::override_value, "client", "guid", sol::nil);

    if (!result.valid()) {
        LOGE("Error occurred: status code {}, reason {}",
            static_cast<std::size_t>(result.status()), result.get<sol::error>().what());
    }
}
