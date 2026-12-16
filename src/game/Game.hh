#pragma once
#include "app/Network.hh"
#include "game/System/Physics.hh"
#include "game/System/Network.hh"
#include "game/System/SoldierAI.hh"
#include "game/System/Timer.hh"
#include "utility/ScriptContext.hh"

namespace game {

class Game
{
private:
    entt::registry m_registry;

    utility::ScriptContext m_script_context;

    game::sys::Time m_time;
    game::sys::Timer m_timer;
    game::sys::Network m_network;
    game::sys::Physics m_physics;
    game::sys::SoldierAI m_soldierai;

    bool m_should_exit = false;

private:
    void GameOver();

public:
    Game(SLNet::RakNetGUID player1, SLNet::RakNetGUID player2, utility::ScriptManager& script_manager);
    ~Game();

    bool Tick();
    void Enqueue(const app::InboundPacket& packet) { m_network.Enqueue(packet); }
    std::pair<SLNet::RakNetGUID, SLNet::RakNetGUID> GetPlayers() const noexcept { return { m_network.m_player1, m_network.m_player2 }; }
};
}
