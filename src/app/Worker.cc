#include "Worker.hh"
#include "app/Network.hh"

using namespace app;
using SLNet::RakNetGUID;

Worker::Worker()
    : m_thread([this]() { while(true) this->Tick(); })
    , m_thread_id(std::hash<std::thread::id> {}(m_thread.get_id()))
{
    m_script_manager.RegisterTypes();
    m_script_manager.RegisterEntity();
    m_script_manager.RegisterComponents();
    m_script_manager.RegisterChipmunk();

    LOGI("worker {} is running...", m_thread_id);
}

Worker::~Worker()
{
    LOGI("worker {} is exiting...", m_thread_id);
    if (m_thread.joinable()) m_thread.join();
}

void Worker::Tick()
{
    std::pair<RakNetGUID, RakNetGUID> pending_game;
    while (m_pending_games.Dequeue(pending_game)) {
        m_games.emplace_front(pending_game.first, pending_game.second, m_script_manager);
        m_belongsto.emplace(pending_game.first, m_games.begin());
        m_belongsto.emplace(pending_game.second, m_games.begin());

        // the operation cannot be placed in LOGI, 
        // because LOGI is a macro that performs two evaluations
        m_game_count.fetch_add(1, std::memory_order_release);
        LOGI("worker {} handled the game from {} and {}, {} game(s) are running",
            m_thread_id, pending_game.first.g, pending_game.second.g,
            m_game_count.load(std::memory_order_acquire));
    }

    InboundPacket ipacket;
    while (m_packets.Dequeue(ipacket)) {
        if (auto iter = m_belongsto.find(ipacket.GetGUID()); iter != m_belongsto.end())
            iter->second->Enqueue(ipacket);
    }

    for (auto before = m_games.before_begin(), iter = m_games.begin(); iter != m_games.end();) {
        if (iter->Tick()) {
            const auto [player1, player2] = iter->GetPlayers();
            m_belongsto.erase(player1); m_belongsto.erase(player2);

            iter = m_games.erase_after(before);
            m_game_count.fetch_sub(1, std::memory_order_release);

            app::Network::FinishGame(player1, player2);

            LOGI("{} game(s) are running on worker {}", m_game_count.load(std::memory_order_acquire),
                m_thread_id);
        } else before = iter++;
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(1));
}
