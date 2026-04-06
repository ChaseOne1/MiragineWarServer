#pragma once
#include "ScriptManager.hh"

namespace utility {
class ScriptContext
{
public:
    // standard module interface
    static constexpr std::string_view SMI_Initialize = "init";
    static constexpr std::string_view SMI_Reload = "reload";

    // ScriptManager& m_script_manager;
    sol::environment m_env;
    sol::state_view m_state { m_env.lua_state() };
    sol::table m_this_module;

public:
    ScriptContext(ScriptManager& script_manager, entt::registry& registry, std::string_view filename);
    ~ScriptContext() = default;

    bool IsReady() const noexcept { return m_env.valid(); }

private:
    sol::table m_package_loaded;

private:
    sol::object LuaRequire(sol::string_view, sol::environment&);
    sol::load_result LoadFileAsModule(const std::string&, sol::environment&);
};
}
