#pragma once

#define APP_SETTINGS_FILE "settings.toml"

class Settings final : public utility::Singleton<Settings>
{
    friend class Singleton<Settings>;

private:
    toml::table m_settings;

private:
    Settings()
        : m_settings(toml::parse_file(APP_SETTINGS_FILE))
    { }

    ~Settings() = default;

public:
    static toml::table& GetSettings() { return GetInstance().m_settings; }
};

#undef APP_SETTINGS_FILE
