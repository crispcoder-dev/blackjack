cmake_minimum_required(VERSION 3.20)
project(Blackjack LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Required for clangd/coc
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

file(MAKE_DIRECTORY "${CMAKE_SOURCE_DIR}/logs")


set(INCLUDES_DIR ${CMAKE_SOURCE_DIR}/includes)

add_executable(
    blackjack
    ${CMAKE_SOURCE_DIR}/src/mains/single_process_main.cpp
)

target_include_directories(
    blackjack PRIVATE
    ${INCLUDES_DIR}

    ${CMAKE_SOURCE_DIR}/src

    ${CMAKE_SOURCE_DIR}/src/cli
    ${CMAKE_SOURCE_DIR}/src/cli/messages
    ${CMAKE_SOURCE_DIR}/src/cli/states

    ${CMAKE_SOURCE_DIR}/src/game
    ${CMAKE_SOURCE_DIR}/src/game/messages
    ${CMAKE_SOURCE_DIR}/src/game/states

    ${CMAKE_SOURCE_DIR}/src/player
    ${CMAKE_SOURCE_DIR}/src/player/messages
    ${CMAKE_SOURCE_DIR}/src/player/states

    ${CMAKE_SOURCE_DIR}/src/utils
)

add_executable(
    blackjack_unit_tests
    ${CMAKE_SOURCE_DIR}/src/unit_test/unit_test_main.cpp
)

target_include_directories(
    blackjack_unit_tests PRIVATE
    ${INCLUDES_DIR}

    ${CMAKE_SOURCE_DIR}/src

    ${CMAKE_SOURCE_DIR}/src/cli
    ${CMAKE_SOURCE_DIR}/src/cli/messages
    ${CMAKE_SOURCE_DIR}/src/cli/states

    ${CMAKE_SOURCE_DIR}/src/game
    ${CMAKE_SOURCE_DIR}/src/game/messages
    ${CMAKE_SOURCE_DIR}/src/game/states

    ${CMAKE_SOURCE_DIR}/src/player
    ${CMAKE_SOURCE_DIR}/src/player/messages
    ${CMAKE_SOURCE_DIR}/src/player/states

    ${CMAKE_SOURCE_DIR}/src/utils
    ${CMAKE_SOURCE_DIR}/src/unit_test
    ${CMAKE_SOURCE_DIR}/src/unit_test/deck
    ${CMAKE_SOURCE_DIR}/src/unit_test/game
    ${CMAKE_SOURCE_DIR}/src/unit_test/cli
    ${CMAKE_SOURCE_DIR}/src/unit_test/player
)
