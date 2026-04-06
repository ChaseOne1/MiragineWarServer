cmake_minimum_required(VERSION 3.26)
project(MiragineWarServer VERSION 0.1.0 LANGUAGES CXX)

#----------------------------------------------------------------

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_POLICY_DEFAULT_CMP0077 NEW)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)
set(SCRIPT_INSTALL_DIR ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/scripts CACHE PATH "script installation directory")

#-----------------------------------------------------------------

file(GLOB_RECURSE SOURCE_FILES CONFIGURE_DEPENDS src/*.cc)
add_executable(${PROJECT_NAME} ${SOURCE_FILES})

#-----------------------------------------------------------------

add_subdirectory(3rdlibs/toml++ EXCLUDE_FROM_ALL)

set(SLIKENET_ENABLE_STATIC OFF)
add_subdirectory(3rdlibs/SLikeNet EXCLUDE_FROM_ALL)

add_subdirectory(3rdlibs/spdlog EXCLUDE_FROM_ALL)

add_subdirectory(3rdlibs/entt EXCLUDE_FROM_ALL)

add_subdirectory(3rdlibs/MiragineWarProtocol EXCLUDE_FROM_ALL)

set(LUA_ROOT "" CACHE PATH "lua root path")
add_subdirectory(3rdlibs/sol2 EXCLUDE_FROM_ALL)

add_subdirectory(3rdlibs/mirrow EXCLUDE_FROM_ALL)

cmake_policy(PUSH)
set(BUILD_DEMOS OFF)
set(BUILD_SHARED OFF)
set(BUILD_STATIC ON)
set(INSTALL_STATIC OFF)
add_subdirectory(3rdlibs/Chipmunk2D EXCLUDE_FROM_ALL)
cmake_policy(POP)

#----------------------------------------------------------------

target_link_directories(${PROJECT_NAME} PRIVATE ${LUA_ROOT}/lib)
target_link_libraries(${PROJECT_NAME} PRIVATE tomlplusplus::tomlplusplus
                                              SLikeNetDLL 
                                              spdlog::spdlog
                                              EnTT::EnTT
                                              lua
                                              sol2::sol2
                                              MWProtocol::MWProtocol
                                              Mirrow::Srefl
                                              chipmunk_static
)
target_precompile_headers(${PROJECT_NAME} PRIVATE src/pch.hh)
target_include_directories(${PROJECT_NAME} PRIVATE src ${LUA_ROOT}/include ${chipmunk_SOURCE_DIR}/include)
target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_17)
target_compile_options(${PROJECT_NAME} PRIVATE -g -Og -fno-rtti)
