#pragma once
#include "utility/SPSCQueue.hh"
#include "utility/Topics.hh"

namespace app {
class InboundPacket;
class Worker;

class Network : public utility::Singleton<Network>
{
    friend class utility::Singleton<Network>;
    using Workers_t = std::forward_list<app::Worker>;

    struct Schedule
    {
        Workers_t::iterator m_worker;
    };

private:
    SLNet::RakPeerInterface* m_rakpeer = SLNet::RakPeerInterface::GetInstance();

    utility::Topics<SLNet::MessageID,
        std::function<void(const InboundPacket& packet)>>
        m_message_handlers;

    Workers_t m_workers;
    std::unordered_map<SLNet::RakNetGUID, Workers_t::iterator> m_belongsto;
    utility::SPSCQueue<std::pair<SLNet::RakNetGUID, SLNet::RakNetGUID>, 16> m_finished_games;

    sol::table m_services;

private:
    Network();
    ~Network();

    static void LuaRpcCall(lua_Integer, lua_Integer,
            PacketPriority, PacketReliability, uint8_t, sol::string_view,
            sol::variadic_args);
    void HandleRpcCall(const InboundPacket&);

    void CreateGame(SLNet::RakNetGUID, SLNet::RakNetGUID);

public:
    void Tick();

    static SLNet::RakPeerInterface* GetRakPeerInterface() { return GetInstance().m_rakpeer; }

    template <typename F>
    static auto Subscribe(SLNet::MessageID id, F&& callback)
    {
        return GetInstance().m_message_handlers.Subscribe(id, std::forward<F>(callback));
    }

    static void Unsubscribe(SLNet::MessageID id, utility::TopicsSubscriberID_t sid)
    {
        GetInstance().m_message_handlers.Unsubscribe(id, sid);
    }

    static void FinishGame(SLNet::RakNetGUID player1, SLNet::RakNetGUID player2) { GetInstance().m_finished_games.Enqueue({ player1, player2 }); }
};

struct InboundPacket
{
public:
    std::shared_ptr<const SLNet::Packet> m_packet;

public:
    InboundPacket() = default;

    explicit InboundPacket(SLNet::Packet* packet)
        : m_packet(packet, [](SLNet::Packet* packet) { Network::GetRakPeerInterface()->DeallocatePacket(packet); })
    { }

    ~InboundPacket() = default;

    SLNet::MessageID GetMessageID() const noexcept
    {
        return reinterpret_cast<SLNet::MessageID>(m_packet->data[0]);
    }

    std::string_view GetPayload() const noexcept
    {
        return std::string_view { reinterpret_cast<const char*>(m_packet->data + 1),
            m_packet->length - 1 };
    }

    SLNet::RakNetGUID GetGUID() const noexcept
    {
        return m_packet->guid;
    }

    std::string GetGUIDString() const noexcept
    {
        return m_packet->guid.ToString();
    }

    template <typename T>
    static void RegisterToLua(T& table)
    {
        auto type = table.template new_usertype<InboundPacket>("InboundPacket", sol::no_constructor);
        type["guid"] = &InboundPacket::GetGUIDString;
    }
};
}
