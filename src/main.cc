#include "app/Network.hh"
#include "utility/ScriptManager.hh"

int main()
{
    utility::ScriptManager::GetInstance();
    app::Network::GetInstance();

    utility::ScriptManager::GetInstance().state().safe_script_file("scripts/main.lua");

    while (true) {
        app::Network::GetInstance().Tick();
    }

    return 0;
}
