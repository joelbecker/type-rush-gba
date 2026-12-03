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

# Regenerate all generated art and headers from tools/
assets:
    python3 tools/gen_assets.py

# Run the host-side puzzle board tests
test:
    mkdir -p build_host
    /Library/Developer/CommandLineTools/usr/bin/clang++ -isysroot /Library/Developer/CommandLineTools/SDKs/MacOSX.sdk -std=c++20 -O1 -Wall -I include tests/test_board.cpp src/board.cpp -o build_host/test_board
    ./build_host/test_board

clean:
    make clean
    rm -rf build_host
