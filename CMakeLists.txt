cmake_minimum_required(VERSION 3.20)
project(Blackjack LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(BJ_BUILD_GUI "Build the SFML GUI (needs the bundled SFML 3.1 and system graphics libraries)" OFF)

find_package(OpenSSL REQUIRED)

# Required for clangd/coc
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

file(MAKE_DIRECTORY "${CMAKE_SOURCE_DIR}/logs")
file(MAKE_DIRECTORY "${CMAKE_SOURCE_DIR}/tmp")

set(INCLUDES_DIR ${CMAKE_SOURCE_DIR}/includes)

set(BJ_CORE_TARGETS bj_single bj_unit_tests bj_cli bj_game bj_player bj_multi)

add_executable(bj_single     ${CMAKE_SOURCE_DIR}/src/mains/single_process.cpp ${CMAKE_SOURCE_DIR}/src/config/config.cpp)
add_executable(bj_unit_tests ${CMAKE_SOURCE_DIR}/src/unit_test/unit_test_main.cpp ${CMAKE_SOURCE_DIR}/src/config/config.cpp)
add_executable(bj_cli        ${CMAKE_SOURCE_DIR}/src/mains/cli_main.cpp ${CMAKE_SOURCE_DIR}/src/config/config.cpp)
add_executable(bj_game       ${CMAKE_SOURCE_DIR}/src/mains/game_main.cpp ${CMAKE_SOURCE_DIR}/src/config/config.cpp)
add_executable(bj_player     ${CMAKE_SOURCE_DIR}/src/mains/player_main.cpp ${CMAKE_SOURCE_DIR}/src/config/config.cpp)
add_executable(bj_multi      ${CMAKE_SOURCE_DIR}/src/mains/multi_process.cpp)
add_executable(bj_integration_tests ${CMAKE_SOURCE_DIR}/src/integration_tests/integration_test_main.cpp)

set(BJ_ALL_TARGETS ${BJ_CORE_TARGETS} bj_integration_tests)

# The integration tests run the bj_multi binary, so the others must be built first.
add_dependencies(bj_integration_tests bj_multi bj_game bj_player bj_cli)
target_compile_definitions(bj_integration_tests PRIVATE BJ_MULTI_PATH="$<TARGET_FILE:bj_multi>")

if(BJ_BUILD_GUI)
  set(SFML_DIR "${CMAKE_SOURCE_DIR}/SFML-3.1.0/lib/cmake/SFML" CACHE PATH "Path to SFMLConfig.cmake")
  find_package(SFML 3.1 COMPONENTS Graphics Window System REQUIRED)

  add_executable(bj_gui ${CMAKE_SOURCE_DIR}/src/mains/gui_main.cpp)
  set_target_properties(bj_gui PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
  )
  target_include_directories(bj_gui PRIVATE "${CMAKE_SOURCE_DIR}/SFML-3.1.0/include")
  target_link_libraries(bj_gui PRIVATE SFML::Graphics SFML::Window SFML::System)

  list(APPEND BJ_ALL_TARGETS bj_gui)
endif()

foreach(tgt ${BJ_ALL_TARGETS})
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
    ${CMAKE_SOURCE_DIR}/src/unit_test
    ${CMAKE_SOURCE_DIR}/src/unit_test/game
    ${CMAKE_SOURCE_DIR}/src/unit_test/player
    ${CMAKE_SOURCE_DIR}/src/unit_test/cli
    ${CMAKE_SOURCE_DIR}/src/utils
  )
endforeach()

foreach(tgt ${BJ_CORE_TARGETS})
  target_link_libraries(${tgt} PRIVATE OpenSSL::SSL OpenSSL::Crypto)
endforeach()

enable_testing()
add_test(NAME unit_tests COMMAND bj_unit_tests)
add_test(NAME integration_tests COMMAND bj_integration_tests WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})
set_tests_properties(integration_tests PROPERTIES TIMEOUT 60)

