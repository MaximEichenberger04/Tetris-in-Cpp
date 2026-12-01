# Tetris in C++

A C++17 Tetris implementation for Windows, playable in the terminal or through a simple raylib graphical interface. Both versions share the same game logic: movement, rotation, collisions, line clearing, and scoring.

## Motivation

I built this project to learn C++ and explore RAII, manual memory management, smart pointers, and templates. Tetris gave me a practical way to combine these concepts with object-oriented programming, including abstraction and polymorphism.

The custom `Grid<T>` manages dynamically allocated memory and supports copying and moving. Separate input and rendering interfaces let the terminal and graphical versions use the same game rules.

## Build and play

Run the commands below in PowerShell from the Tetris folder. Close the game before rebuilding.

### Terminal version

Requires a MinGW-w64 toolchain with `g++` and `windres` available on `PATH`, such as MSYS2 UCRT64.

```powershell
.\build.ps1
.\tetris.exe
```

Play directly in a Windows terminal. This version uses medium difficulty and the seven-bag randomizer.

### Graphical version (raylib)

Install the [raylib Windows package](https://raysan5.itch.io/raylib) under `C:\raylib`. The build script expects its bundled compiler, headers, and libraries under `C:\raylib\w64devkit`. If installed elsewhere, adjust `$raylibRoot` in `build-raylib.ps1`.

```powershell
.\build-raylib.ps1
.\tetris-raylib.exe
```

Use the title menu to choose difficulty, independent random pieces or seven-bag generation, and music settings. Click **Start** to play.

**Controls:** A/D or Left/Right to move, W/Up to rotate, S/Down to drop one step, Space to hard drop, and Q/Escape to quit. Each cleared row earns 100 points. Quit and relaunch to start a new game.

## Music

The graphical menu offers the classic Tetris theme, **Cloud** (my own BeepBox song), and **Upbeat**. Cloud uses 60% of its original amplitude; Upbeat and the other audio use 30%. Music loops during play, and a death sound plays once at game over. Audio is embedded in the executable at reduced volume; no separate WAV files are needed to play. Music Off also mutes the death sound.

## Tests

```powershell
.\test.ps1
```

Runs eight test programs covering grid memory management, collisions, row clearing, game logic, piece generation, input/rendering, menu settings, and audio transitions. The script uses the raylib toolchain above; adjust `$toolchain` in `test.ps1` if needed. Test executables are generated in `build/`.

## License

Copyright 2026 Maxim Eichenberger.

The project source code is licensed under the Apache License, Version 2.0. See [LICENSE](LICENSE) for the full terms.

Third-party music, assets, and libraries remain subject to their respective licenses.
