#! /bin/bash

# Verify blackjack directory exists. It should be defined to set relative paths for other scripts.
if [ ! -d "$BLACKJACK_DIR" ]; then
    echo "Blackjack root directory not defined."
    echo 'Run "source ./scripts/env.sh" from blackjack root directory to set environment variables.'
    exit 1
fi

# Create build directory.
if [ ! -d "$TARGET_DIR" ]; then
    echo "Making target dir."
    mkdir "$TARGET_DIR"
fi

# Create logs directory.
if [ ! -d "$LOGS_DIR" ]; then
    echo "Making logs dir."
    mkdir "$LOGS_DIR"
fi

# Create tmp directory.
if [ ! -d "$TMP_DIR" ]; then
    echo "Making tmp dir."
    mkdir "$TMP_DIR"
fi

includes="$BLACKJACK_DIR/includes"
src="$BLACKJACK_DIR/src"

INCLUDE_FLAGS=(
    "-I$includes"
    "-I$src"
    "-I$src/cli"
    "-I$src/cli/messages"
    "-I$src/cli/states"
    "-I$src/game"
    "-I$src/game/messages"
    "-I$src/game/states"
    "-I$src/player"
    "-I$src/player/messages"
    "-I$src/player/states"
    "-I$src/utils"
)

# Map each main source file to its desired executable name.
declare -A TARGETS=(
    ["multi_process"]="bj_multi"
    ["cli_main"]="bj_cli"
    ["player_main"]="bj_player"
    ["game_main"]="bj_game"
)

overall_status=0

for name in "${!TARGETS[@]}"; do
    exe="${TARGETS[$name]}"
    build_log="$LOGS_DIR/build_${name}.txt"

    compile=(
        g++ -std=c++11 "$src/mains/$name.cpp" "$src/config/config.cpp"
        "${INCLUDE_FLAGS[@]}"
        -o "$TARGET_DIR/$exe"
        -lcrypto -lssl
    )

    echo "----- Compiling $name.cpp -> $exe -----"
    echo "${compile[*]}"

    "${compile[@]}" 2>&1 | tee "$build_log"
    status=${PIPESTATUS[0]}

    if [ "$status" -ne 0 ]; then
        echo "Build failed for $name.cpp (see $build_log)"
        overall_status=1
    else
        echo "Built $TARGET_DIR/$exe"
    fi
    echo
done

exit "$overall_status"
