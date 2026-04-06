#pragma once

#include <string_view>
#include <array>
#include <vector>
#include <list>
#include <unordered_map>
#include <chrono>
#include <atomic>
#include <thread>
#include <forward_list>
#include <queue>
#include <filesystem>

#include <toml++/toml.hpp>
#define SPDLOG_ACTIVE_LEVEL SPDLOG_LEVEL_TRACE
#include <spdlog/spdlog.h>
#include <spdlog/fmt/fmt.h>
#include <entt/entt.hpp>
#include <slikenet/peerinterface.h>
#include <slikenet/MessageIdentifiers.h>
#include <slikenet/types.h>
#include <slikenet/BitStream.h>
#include <slikenet/GetTime.h>
#include <sol/sol.hpp>
#include <mirrow/srefl/srefl.hpp>
#include <chipmunk/chipmunk.h>
#include <chipmunk/chipmunk_structs.h>
#include <mirrow/srefl/reflect.hpp>

#include "utility/Singleton.hh"
#include "utility/RakNetGUIDHash.hh"
#include "utility/Logger.hh"
