#pragma once
#include "app/Network.hh"
#include "utility/Topics.hh"

namespace game::sys {
class Network
{
public:
    const SLNet::RakNetGUID m_player1, m_player2;

public:
    Network(SLNet::RakNetGUID player1, SLNet::RakNetGUID player2, sol::environment& env);
    ~Network() = default;

    void Tick();

    void Enqueue(const app::InboundPacket& packet) { m_packets.emplace_back(packet); }

    template <typename Callback>
    utility::TopicsSubscriberID_t Subscribe(SLNet::MessageID mid, Callback&& callback)
    {
        return m_subscribers.Subscribe(mid, std::forward<Callback>(callback));
    }

    void Unsubscribe(SLNet::MessageID mid, utility::TopicsSubscriberID_t sid)
    {
        m_subscribers.Unsubscribe(mid, sid);
    }

    // if broadcast is true, the systemIdentifier will be ignore,
    // and the message will be sent to player1 and player2.
    // else the message wiil be sent to the systemIdentifier
    void Send(const SLNet::BitStream* bitStream,
        PacketPriority priority, PacketReliability reliability, char orderingChannel, bool broadcast,
        const SLNet::AddressOrGUID systemIdentifier = SLNet::UNASSIGNED_SYSTEM_ADDRESS);

private:
    std::list<app::InboundPacket> m_packets;

    utility::Topics<SLNet::MessageID, std::function<void(const app::InboundPacket&)>> m_subscribers;

    sol::environment& m_env;

    sol::table m_services;

private:
    static void LuaRpcCall(lua_Integer, lua_Integer,
        PacketPriority, PacketReliability, uint8_t, sol::string_view,
        sol::variadic_args);
    void HandleRpcCall(const app::InboundPacket&);
};
}
