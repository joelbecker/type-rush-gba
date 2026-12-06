export DEVKITPRO := "/opt/devkitpro"
export DEVKITARM := "/opt/devkitpro/devkitARM"

rom := "type-rush.gba"

# Open the current ROM in mGBA (does not rebuild; use `just build` or `just run`)
play:
    open -a mGBA {{rom}}

# Rebuild, then play
run: build play

# Regenerate graphics and build the ROM
build: assets
    make -j8

# The Miyoo Mini Plus (Onion OS) that `just send` copies the ROM to over FTP. Each can be
# overridden for one run with an environment variable, e.g. MIYOO_HOST=192.168.0.42 just send
miyoo_host := env_var_or_default("MIYOO_HOST", "192.168.2.155")
miyoo_port := env_var_or_default("MIYOO_PORT", "21")
miyoo_user := env_var_or_default("MIYOO_USER", "onion")
miyoo_password := env_var_or_default("MIYOO_PASSWORD", "onion")
miyoo_dir := env_var_or_default("MIYOO_DIR", "/Roms/GBA/_goodstuff/") # Absolute path on the Miyoo
miyoo_rom := env_var_or_default("MIYOO_ROM", "type-rush.gba") # File name on the Miyoo

# Copy the most recently built ROM to the Miyoo over FTP, replacing the old one (does not
# rebuild; use `just build` first). Join the Miyoo's network first. The DELE runs before the
# upload; its leading * ignores a missing file. The URL's double slash makes miyoo_dir
# absolute rather than relative to the FTP login folder.
send:
    @test -f {{rom}} || { echo "{{rom}} not found, build it first with: just build"; exit 1; }
    curl --fail --show-error --progress-bar --connect-timeout 5 \
        --user "{{miyoo_user}}:{{miyoo_password}}" \
        --quote "*DELE {{miyoo_dir}}/{{miyoo_rom}}" \
        --upload-file "{{rom}}" \
        "ftp://{{miyoo_host}}:{{miyoo_port}}/{{miyoo_dir}}/{{miyoo_rom}}"
    @echo "Sent {{rom}} to {{miyoo_host}}:{{miyoo_dir}}/{{miyoo_rom}}"

mgba := "/Applications/mGBA.app/Contents/MacOS/mGBA"
debug_rom := "type-rush-debug.gba"

# Build the debug ROM: the same game with stack traces (an assert logs its call chain). It is
# built in build_debug/ as type-rush-debug.gba, so the normal ROM and `just send` are untouched.
debug-build: assets
    make -j8 BUILD=build_debug TARGET=type-rush-debug STACKTRACE=1

# Build the debug ROM and play it in mGBA, logging to logs/. Game messages (BN_LOG, asserts,
# stack traces) go to logs/game.log once mGBA closes; logs/mgba.log keeps everything mGBA
# logged at warning level or above. The debug ROM keeps its own save, type-rush-debug.sav.
debug: debug-build
    @test -x {{mgba}} || { echo "mGBA not found, install it with: brew install --cask mgba"; exit 1; }
    @mkdir -p logs && rm -f logs/mgba.log logs/game.log
    -{{mgba}} -l 7 -C logToFile=1 -C logFile="{{justfile_directory()}}/logs/mgba.log" {{debug_rom}}
    @grep "GBA Debug:" logs/mgba.log | sed 's/^.*GBA Debug: //' > logs/game.log 2>/dev/null; \
        echo "Wrote logs/game.log ($(wc -l < logs/game.log | tr -d ' ') lines)"

# Regenerate all generated art and headers from tools/
assets:
    python3 tools/gen_assets.py

# Run the host-side tests (puzzle board, difficulty categories)
test:
    mkdir -p build_host
    /Library/Developer/CommandLineTools/usr/bin/clang++ -isysroot /Library/Developer/CommandLineTools/SDKs/MacOSX.sdk -std=c++20 -O1 -Wall -I include tests/test_board.cpp src/board.cpp -o build_host/test_board
    ./build_host/test_board
    /Library/Developer/CommandLineTools/usr/bin/clang++ -isysroot /Library/Developer/CommandLineTools/SDKs/MacOSX.sdk -std=c++20 -O1 -Wall -I include tests/test_difficulty.cpp src/difficulty.cpp src/setting_defs.cpp -o build_host/test_difficulty
    ./build_host/test_difficulty

# Head-to-head balance simulation: every final form against every other with a bot player,
# late game by default (pass options through, e.g. `just balance --type-only --seeds 40`;
# see tools/balance_sim.cpp). Results land in logs/balance.csv.
balance *args:
    mkdir -p logs
    /Library/Developer/CommandLineTools/usr/bin/clang++ -isysroot /Library/Developer/CommandLineTools/SDKs/MacOSX.sdk -std=c++20 -O2 -pthread -I include tools/balance_sim.cpp src/board.cpp src/run_state.cpp src/difficulty.cpp src/setting_defs.cpp src/abilities.cpp -o logs/balance_sim
    ./logs/balance_sim --depth 26 --seeds 10 {{args}} > logs/balance.csv
    python3 tools/balance_report.py logs/balance.csv

clean:
    make clean
    rm -rf build_host build_debug type-rush-debug.elf type-rush-debug.gba
