# Linux player

This is a standalone native build of the game runtime, not an emulator or
the repository's demo. The build uses an explicit source list under
`src/game` and the shared platform interfaces. It does not download data
or run the original DOS executable.

## Requirements

- Linux, a C11 compiler and CMake 3.18 or newer.
- For the windowed player: pkg-config and SDL2 development files (2.0.12+).
- Your own complete, unpacked DOS installation. Use the directory that
  contains `START.EXE`, `GAME.OVR`, `POOL.CFG`, `ITEMS` and the DAX files.
  Keep original filenames and uppercase spelling on case-sensitive systems.
  A copy of the game manual may also be needed. No original data is included.
  Other editions and modified data files may not work.

## Build and play

From the repository root, set `GAME_DIR` to your installation directory.
Keep both the installation and saves outside the checkout.

```sh
cmake -S game -B build/linux
cmake --build build/linux
SAVE_DIR="${XDG_DATA_HOME:-$HOME/.local/share}/poolrad/saves"
mkdir -p -m 700 "$SAVE_DIR"
./game/play.sh build/linux "$GAME_DIR" "$SAVE_DIR"
```

The launcher runs `build/linux/poolrad --game "$GAME_DIR" --save "$SAVE_DIR"`.
Both directories must already exist, must not contain one another, and
must resolve to paths shorter than 256 bytes. Use a dedicated private
writable save directory, not a directory shared with another application.
Original files are read in place. The player looks up save files in the
save directory first and writes there, including when an original slot
was loaded. Back up existing saves before use.

Use the highlighted command letters and Enter. Home and End move through
vertical lists. Escape backs out where the game allows it. Run the
executable with `--help` for options.

## Headless build

The default build also produces `poolrad-headless`. To build without SDL2:

```sh
cmake -S game -B build/headless -DPOOLRAD_SDL2=OFF
cmake --build build/headless
build/headless/poolrad-headless --headless --game "$GAME_DIR" --save "$SAVE_DIR" \
    --keys '  ' --ticks 100 --dump menu.png
```

The screenshot is written under `$SAVE_DIR`, not the current directory.
Use a plain PNG or PPM filename. Keep screenshots, game data and saved
characters private. Use only trusted local data; this is not a sandbox.

## Scope

The runtime is a work in progress. A successful build is not verification
of every encounter, editor path, timing detail or save format. This build
needs the native area sources, shared headers and text location catalog
in the same checkout. It does not substitute older recovered functions,
test services or prebuilt objects for missing source files.
