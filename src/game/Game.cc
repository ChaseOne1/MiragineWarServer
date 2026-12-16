#include "Game.hh"

using namespace game;
using SLNet::RakNetGUID;

Game::Game(RakNetGUID player1, RakNetGUID player2, utility::ScriptManager& script_manager)
    : m_script_context(script_manager, m_registry, "game.lua")
    , m_time(m_script_context.m_env)
    , m_timer(m_time, m_script_context.m_env)
    , m_network(player1, player2, m_script_context.m_env)
    , m_physics(m_time, m_registry, m_network)
    , m_soldierai(m_registry, m_physics, m_network)
    , m_should_exit(!m_script_context.IsReady())
{
    if (m_should_exit) return;

    // builtin
    sol::state_view state(m_script_context.m_env.lua_state());
    sol::table match = state.script(R"(return require("builtin.match"))", m_script_context.m_env); // match
    match["player1"]["guid"] = std::string(player1.ToString());
    match["player2"]["guid"] = std::string(player2.ToString());
    match["finished"] = [this]() { m_should_exit = true; };

    if (const auto result = m_script_context.m_this_module[utility::ScriptContext::SMI_Initialize]
            .get<sol::protected_function>()();
        !result.valid()) {
        LOGE("Error occured: status = {}, reason = {}",
            static_cast<std::size_t>(result.status()), result.get<sol::error>().what());
    }
}

Game::~Game()
{
    LOGI("the game between {} and {} is over", m_network.m_player1.g, m_network.m_player2.g);
}

bool Game::Tick()
{
    m_time.Tick();
    m_timer.Tick();

    while (m_time.FixedTick()) {
        m_network.Tick();
        m_physics.Tick();
        m_soldierai.Tick();
    }

    return m_should_exit;
}
