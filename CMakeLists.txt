cmake_minimum_required(VERSION 3.20)
project(Blackjack LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(BJ_BUILD_GUI "Build the SFML GUI (downloads and compiles SFML 3.1.0; needs the system graphics libraries)" OFF)

# Required for clangd/coc
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

file(MAKE_DIRECTORY "${CMAKE_SOURCE_DIR}/logs")
file(MAKE_DIRECTORY "${CMAKE_SOURCE_DIR}/tmp")

set(INCLUDES_DIR ${CMAKE_SOURCE_DIR}/includes)

set(BJ_CORE_TARGETS bj_single bj_unit_tests bj_component_tests bj_cli bj_game bj_player bj_multi)

add_executable(bj_single     ${CMAKE_SOURCE_DIR}/src/mains/single_process.cpp)
add_executable(bj_unit_tests ${CMAKE_SOURCE_DIR}/src/test/unit/unit_test_main.cpp)
add_executable(bj_component_tests ${CMAKE_SOURCE_DIR}/src/test/component/component_test_main.cpp)
add_executable(bj_cli        ${CMAKE_SOURCE_DIR}/src/mains/cli_main.cpp)
add_executable(bj_game       ${CMAKE_SOURCE_DIR}/src/mains/game_main.cpp)
add_executable(bj_player     ${CMAKE_SOURCE_DIR}/src/mains/player_main.cpp)
add_executable(bj_multi      ${CMAKE_SOURCE_DIR}/src/mains/multi_process.cpp)
add_executable(bj_integration_tests ${CMAKE_SOURCE_DIR}/src/test/integration/integration_test_main.cpp)

set(BJ_ALL_TARGETS ${BJ_CORE_TARGETS} bj_integration_tests)

# The integration tests run the bj_multi binary, so the others must be built first.
add_dependencies(bj_integration_tests bj_multi bj_game bj_player bj_cli)
target_compile_definitions(bj_integration_tests PRIVATE
  BJ_MULTI_PATH="$<TARGET_FILE:bj_multi>"
  BJ_GAME_PATH="$<TARGET_FILE:bj_game>"
  BJ_PLAYER_PATH="$<TARGET_FILE:bj_player>"
  BJ_CLI_PATH="$<TARGET_FILE:bj_cli>")

if(BJ_BUILD_GUI)
  # SFML is downloaded and compiled at configure time, pinned to the commit
  # behind the 3.1.0 tag, and linked statically into bj_gui.
  include(FetchContent)
  # Normal variables, not cache entries, so they do not outlive this configure.
  # SFML's option() calls respect them.
  set(BUILD_SHARED_LIBS OFF)
  set(SFML_BUILD_AUDIO OFF)
  set(SFML_BUILD_NETWORK OFF)
  FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 8835b6b955c96fa1ad1278a8dae6f05c4143effc # 3.1.0
  )
  FetchContent_MakeAvailable(SFML)

  add_executable(bj_gui ${CMAKE_SOURCE_DIR}/src/mains/gui_main.cpp)
  target_link_libraries(bj_gui PRIVATE SFML::Graphics SFML::Window SFML::System)

  list(APPEND BJ_ALL_TARGETS bj_gui)
endif()

# The binaries go in bin/, apart from the object files and the CMake and Ninja
# files in the build folder. bj_multi starts bj_game, bj_player and bj_cli from
# the folder it is in, so they must stay together.
set(BJ_BIN_DIR ${CMAKE_SOURCE_DIR}/bin)

foreach(tgt ${BJ_ALL_TARGETS})
  set_target_properties(${tgt} PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${BJ_BIN_DIR})
  target_include_directories(${tgt} PRIVATE
    ${INCLUDES_DIR}
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/ipc
    ${CMAKE_SOURCE_DIR}/src/cli
    ${CMAKE_SOURCE_DIR}/src/cli/messages
    ${CMAKE_SOURCE_DIR}/src/cli/states
    ${CMAKE_SOURCE_DIR}/src/game
    ${CMAKE_SOURCE_DIR}/src/game/messages
    ${CMAKE_SOURCE_DIR}/src/game/states
    ${CMAKE_SOURCE_DIR}/src/player
    ${CMAKE_SOURCE_DIR}/src/player/messages
    ${CMAKE_SOURCE_DIR}/src/player/states
    ${CMAKE_SOURCE_DIR}/src/subsystem
    ${CMAKE_SOURCE_DIR}/src/utils
  )
endforeach()


enable_testing()
add_test(NAME unit_tests COMMAND bj_unit_tests WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})
add_test(NAME component_tests COMMAND bj_component_tests WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})
add_test(NAME integration_tests COMMAND bj_integration_tests WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})
set_tests_properties(integration_tests PROPERTIES TIMEOUT 60)

