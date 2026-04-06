#include "ScriptContext.hh"

using namespace utility;

ScriptContext::ScriptContext(ScriptManager& script_manager, entt::registry& registry, std::string_view filename)
    : m_env(script_manager, sol::create, script_manager.state().globals())
    , m_package_loaded(script_manager, sol::create)
{
    // isolation module cache
    m_env["require"] = [this](const sol::string_view name, sol::this_environment env) { return LuaRequire(name, env); };
    m_env["package"] = m_state.create_table_with("loaded", m_package_loaded);
    for (const auto& [k, v] : m_state["package"]["loaded"].get<sol::table>()) {
        m_package_loaded[k] = v;
    }

    m_env[utility::detail::LUA_REGISTRY_KEY] = &registry;

    sol::load_result script { m_state.load_file(ScriptManager::GetScriptFilePathString(filename)) };
    if (!script.valid()) {
        LOGE("load {} failed, status: {}", filename, static_cast<std::size_t>(script.status()));
        m_env = sol::nil;
        return;
    }

    sol::protected_function script_func = script.get<sol::protected_function>();
    sol::set_environment(m_env, script_func);
    if (const auto result = script_func(); result.valid() && result.get_type() == sol::type::table) {
        m_this_module = result.get<sol::table>();
    } else {
        LOGE("do {} failed, status: {}", filename, static_cast<std::size_t>(result.status()));
        m_env = sol::nil;
        return;
    }
}

sol::load_result ScriptContext::LoadFileAsModule(const std::string& path, sol::environment& env)
{
    sol::load_status status = static_cast<sol::load_status>(luaL_loadfilex(env.lua_state(), path.c_str(),
        sol::to_string(sol::load_mode::any).c_str()));
    if (status == sol::load_status::ok) {
        env.push();
        lua_setupvalue(env.lua_state(), -2, 1);
    }
    return sol::load_result(env.lua_state(), sol::absolute_index(env.lua_state(), -1), 1, 1, status);
}

sol::object ScriptContext::LuaRequire(sol::string_view name, sol::environment& env)
{
    if (sol::object module = m_package_loaded[name]; module.valid())
        return module;

    std::string path(name.size(), '\0');
    std::replace_copy(name.cbegin(), name.cend(), path.begin(), '.', '/');
    path = ScriptManager::SCRIPT_ROOT_PATH.string() + path + ".lua";

    sol::load_result result = LoadFileAsModule(path, env);
    if (!result.valid()) {
        LOGE("do {} failed when require, status: {}", path, static_cast<std::size_t>(result.status()));
        return {};
    }

    sol::object new_module = result();
    m_package_loaded[name] = new_module;

    return new_module;
}
