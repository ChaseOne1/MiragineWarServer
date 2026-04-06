#pragma once

namespace utility::detail {
constexpr std::string_view LUA_REGISTRY_KEY = "_registry_";
}

namespace utility {
class ScriptManager
{
public:
    inline static const std::filesystem::path SCRIPT_ROOT_PATH = "scripts/";

public:
    ScriptManager();
    ~ScriptManager() = default;

    static ScriptManager& GetInstance() noexcept
    {
        static ScriptManager inst;
        return inst;
    }

    static std::filesystem::path GetScriptFilePath(std::string_view file_name) { return SCRIPT_ROOT_PATH / file_name; }
    static std::string GetScriptFilePathString(std::string_view file_name) { return (SCRIPT_ROOT_PATH / file_name).string(); }

    sol::state& state() noexcept { return m_state; }
    operator sol::state&() noexcept { return m_state; }
    operator lua_State*() noexcept { return m_state.lua_state(); }

    void RegisterTypes();
    void RegisterEntity();
    void RegisterComponents();
    void RegisterChipmunk();

private:
    sol::state m_state;

};
}
