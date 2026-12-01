# Terminal Tetris

A C++17 learning project for Windows: custom Grid template, seven-piece bags,
collision checks, rotation, line clearing, scoring, and terminal controls.

## Build and play

From the Tetris folder in PowerShell, with the MSYS2 UCRT64 g++ compiler on PATH:

```powershell
.\build.ps1
.\tetris.exe
```

Run directly in a Windows terminal with at least 55 columns and 27 rows.
Do not redirect output. Click the terminal to focus it.

| Key | Action |
|---|---|
| A / Left | Move left |
| D / Right | Move right |
| W / Up | Rotate clockwise |
| S / Down | Move down; lock if blocked |
| Space | Hard drop and lock |
| Q / Escape | Quit, including after game over |

Gravity currently acts every 0.5 seconds. Each cleared row earns 100 points.
Rotations that collide are rejected; there are no wall kicks or lock delay.
The final board stays visible after game over. Quit and rerun to restart.
Normal quitting restores the previous screen and cursor.

## Music and rebuilding

The build embeds assets/tetris_soundtrack_30pct.wav as a Windows WAVE resource in
tetris.exe. No separate WAV is needed at runtime. Keep the original WAV in the
project for rebuilding. The embedded version has 30% of the original sample
amplitude; assets/tetris_soundtrack.wav remains the unchanged original.
The menu offers Tetris theme (resource 101) and My upbeat song (resource 102).
The upbeat track comes from assets/8bit-upbeat-1.wav; its _30pct.wav copy is
embedded. Game over replaces the music with resource 103, game-over_30pct.wav,
exactly once. Both new clips have 30% of their original sample amplitude;
original uploads are unchanged. Music Off mutes background music and the effect.
Quitting or destruction stops any remaining audio. All three clips are embedded,
so no external audio files are needed to run either executable.

Close the game and run .\build.ps1 after changing source code or the soundtrack.
The script uses windres and g++ from MSYS2 and links the Windows winmm library.
The full equivalent commands, run from this folder, are:

```powershell
New-Item -ItemType Directory -Force build
windres -I assets assets/music.rc -O coff -o build/music.o
g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp src/Application.cpp src/core/Board.cpp src/core/Piece.cpp src/core/PieceGenerator.cpp src/core/Game.cpp src/platform/terminal/TerminalInput.cpp src/platform/terminal/TerminalRenderer.cpp src/platform/terminal/MusicPlayer.cpp build/music.o -o tetris.exe -lwinmm
```

Change fallInterval_ in src/core/Game.h to change speed: smaller positive values
mean faster falling. Keep fallTimer_ initialized to zero: it accumulates elapsed
time and resets when a piece spawns. Timing tests currently assume 0.5 seconds.

## Graphical version (raylib)

With raylib installed in C:/raylib, run from this folder:

```powershell
.\build-raylib.ps1
.\tetris-raylib.exe
```

This uses the compiler bundled with raylib and embeds the same quiet soundtrack.
The title screen appears before a game is constructed. Click difficulty (0.8,
0.5, or 0.25 seconds per downward step), independent random or seven-bag,
music On/Off, and a soundtrack, then START. Music does not play in the menu.
Both Tetris theme and My upbeat song are included. The chosen track is remembered
when music is switched off. Closing the menu does not start a game.
The terminal version still uses build.ps1 and tetris.exe. Each frontend has one
entry point: src/main.cpp for the terminal, src/main_raylib.cpp for graphics.
Do not compile both entry points into the same executable.

RaylibWindow owns the window lifetime. RaylibInput converts keys to Actions.
RaylibRenderer draws Board cells, then overlays occupied squares of activePiece.
Cell (x,y) becomes pixel (boardX + x*cellSize, boardY + y*cellSize).
Game/Board/Grid/Piece contain no raylib code. Application still handles timing.
There is no second SetTargetFPS limiter. Movement/soft drop support key repeat;
rotation and hard drop act once per press. Q/Escape or the close button exits.

Function reference: https://www.raylib.com/cheatsheet/cheatsheet.html
Installed reference: C:/raylib/w64devkit/include/raylib.h

For CMake, configure a fresh build directory with the bundled compiler and
-DTETRIS_BUILD_RAYLIB=ON; RAYLIB_ROOT defaults to C:/raylib/w64devkit.

## Optional CMake terminal build

If CMake and Ninja are installed, with the same compiler on PATH:

```powershell
cmake -S . -B build -G Ninja
cmake --build build
ctest --test-dir build --output-on-failure
.\build\tetris.exe
```

## Follow the code

1. main.cpp constructs terminal input, terminal renderer, and Application.
2. Application owns Game and the interface implementations using unique_ptr.
   Each iteration measures time, polls keys, handles quit, updates gravity,
   applies player actions, renders, and sleeps briefly.
3. Game tries movement/rotation on a copy. Board accepts or rejects placement.
4. Gravity accumulates elapsed seconds. A blocked downward step locks the piece,
   clears rows, awards points, and spawns the next piece with a fresh timer.
5. Board owns settled cells. Piece owns the falling shape and its position.
   The renderer overlays them without changing the game.
6. PieceGenerator shuffles seven types. Grid owns the dynamically allocated arrays.

Rendering uses ANSI escape sequences, enabled with Windows console APIs.
Input uses _kbhit/_getch so it does not wait for Enter. Arrow keys are supported.
Quit is handled by Application; game-over actions are ignored by Game.
The renderer destructor restores the terminal when Application is destroyed.

## Tests

Run all eight test programs from PowerShell with `.\test.ps1`.
AudioTransitionTests checks that game over plays the effect once, subsequent
frames do not replay it, disabling music mutes it, and quitting stops audio.
GridTests checks indexing, bounds, copying/moving, self-assignment, and element
lifetimes. BoardTests checks collisions, valid/invalid locking, and single,
adjacent, separated, and four-row clears. GameTests, PieceGeneratorTests,
ApplicationTests, and RaylibFrontendTests cover game flow and frontend behavior.
Each test file has its own main; do not combine them with src/main.cpp.
The raylib tests record draw calls without opening a real window. The current
window is 1200x700 and accommodates 20 rows of 32px cells starting at y=20.
