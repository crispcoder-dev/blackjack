# Blackjack

This is a blackjack game written in c++ for the linux terminal.
It is currently playable from the terminal only.
It was made as a personal project for boot.dev

## Disclaimer

This game is not intended for use with real money.
This game is for entertainment and learning purposes only.

## Goals

The goals of this project are to practice c++ coding and project design.
It is a future goal to create a simple gui using a library or the terminal.

## Dependencies

This game was written in c++11.
I have included bash scripts to build the project using gcc, or you can use CMake with clang.

## Bash Script Setup

1. Run "source ./env.sh" from the blackjack directory. The blackjack directory should be the root of the project.

### Compiling and Running

1. Run the setup instruction to set environment variables.
2. Run target.sh from the root of the project to create the target directory
   and compile the program.
3. Run gui.sh to create the target directory and compile the game with gui enabled.
4. Run unit_test.sh to create the unit_test executable in the target directory.

### Unit Testing

1. Perform setup instructions to set environment variables.
2. Run ./target/unit_test to execute tests.
3. View results in logs directory.

### Logs

1. Log files are generated in the logs directory after building or running a compiled target.
2. Run "tail -f \<logfile name\>" from within the logs directory to view logs while
   the game is running. The blackjack runtime log is the log for the game.

### Cleaning

1. Perform Setup instructions to set environment variables.
2. Run the clean.sh script to remove all build and log files.

## Building with CMake

I have added a CMakelists.txt that can be used to build the project with cmake.
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
