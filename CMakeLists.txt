cmake_minimum_required(VERSION 3.20)
project(Blackjack LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SFML_DIR "${CMAKE_SOURCE_DIR}/SFML-3.1.0/lib/cmake/SFML" CACHE PATH "" FORCE)
find_package(SFML 3.1 COMPONENTS Graphics Window System REQUIRED)
find_package(OpenSSL REQUIRED)

# Required for clangd/coc
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


file(MAKE_DIRECTORY "${CMAKE_SOURCE_DIR}/logs")
file(MAKE_DIRECTORY "${CMAKE_SOURCE_DIR}/tmp")

set(INCLUDES_DIR ${CMAKE_SOURCE_DIR}/includes)

add_executable(blackjack_single    ${CMAKE_SOURCE_DIR}/src/mains/single_process.cpp ${CMAKE_SOURCE_DIR}/src/config/config.cpp)
add_executable(blackjack_single_unit_tests ${CMAKE_SOURCE_DIR}/src/unit_test/unit_test_main.cpp ${CMAKE_SOURCE_DIR}/src/config/config.cpp)
add_executable(blackjack_cli    ${CMAKE_SOURCE_DIR}/src/mains/cli_main.cpp ${CMAKE_SOURCE_DIR}/src/config/config.cpp)
add_executable(blackjack_game   ${CMAKE_SOURCE_DIR}/src/mains/game_main.cpp ${CMAKE_SOURCE_DIR}/src/config/config.cpp)
add_executable(blackjack_player ${CMAKE_SOURCE_DIR}/src/mains/player_main.cpp ${CMAKE_SOURCE_DIR}/src/config/config.cpp)
add_executable(blackjack_multi  ${CMAKE_SOURCE_DIR}/src/mains/multi_process.cpp)
add_executable(blackjack_gui    ${CMAKE_SOURCE_DIR}/src/mains/gui_main.cpp)


set_target_properties(blackjack_gui PROPERTIES
  CXX_STANDARD 17
  CXX_STANDARD_REQUIRED ON
)

foreach(tgt blackjack_single blackjack_single_unit_tests blackjack_cli blackjack_game blackjack_player blackjack_multi blackjack_gui)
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

foreach(tgt blackjack_single blackjack_single_unit_tests blackjack_cli blackjack_game blackjack_player blackjack_multi)
  target_link_libraries(${tgt} PRIVATE OpenSSL::SSL OpenSSL::Crypto)
endforeach()

target_link_libraries(blackjack_gui PRIVATE sfml-graphics sfml-window sfml-system)
