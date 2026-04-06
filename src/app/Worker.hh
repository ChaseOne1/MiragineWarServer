#pragma once
#include "Network.hh"
#include "utility/SPSCQueue.hh"
#include "game/Game.hh"
#include "utility/ScriptManager.hh"

namespace app {
class Worker
{
private:
    // TODO: configurable
    static constexpr std::chrono::milliseconds msc_interval { 50 };

    std::thread m_thread;
    const std::size_t m_thread_id;

    std::atomic_size_t m_game_count = 0;
    std::forward_list<game::Game> m_games;
    utility::SPSCQueue<std::pair<SLNet::RakNetGUID, SLNet::RakNetGUID>, 16u> m_pending_games;
    std::unordered_map<SLNet::RakNetGUID, decltype(m_games)::iterator> m_belongsto;

    utility::SPSCQueue<InboundPacket, 64u> m_packets;

    utility::ScriptManager m_script_manager;

private:
    void Tick();

public:
    Worker();
    Worker(const Worker&) = delete;
    Worker(Worker&&) = delete;
    ~Worker();

    Worker& operator=(const Worker&) = delete;
    Worker& operator=(Worker&&) = delete;

    bool Enqueue(const InboundPacket& packet) { return m_packets.Enqueue(packet); }
    void Enqueue(SLNet::RakNetGUID player1, SLNet::RakNetGUID player2) { m_pending_games.Enqueue({ player1, player2 }); }
};
}
