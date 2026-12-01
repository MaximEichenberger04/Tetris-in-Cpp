$ErrorActionPreference = 'Stop'
$raylibRoot = 'C:/raylib/w64devkit'
Push-Location $PSScriptRoot
try {
    New-Item -ItemType Directory -Path 'build' -Force | Out-Null
    & "$raylibRoot/bin/windres.exe" -I assets assets/music.rc -O coff -o build/music-raylib.o
    if ($LASTEXITCODE -ne 0) { throw 'Music resource compilation failed.' }
    $sources = @(
        'src/main_raylib.cpp', 'src/Application.cpp',
        'src/core/Board.cpp', 'src/core/Piece.cpp',
        'src/core/PieceGenerator.cpp', 'src/core/Game.cpp',
        'src/platform/raylib/RayLibWindow.cpp',
        'src/platform/raylib/RaylibRenderer.cpp',
        'src/platform/raylib/RaylibInput.cpp',
        'src/platform/raylib/RaylibMenu.cpp',
        'src/platform/terminal/MusicPlayer.cpp'
    )
    & "$raylibRoot/bin/g++.exe" -std=c++17 -Wall -Wextra -pedantic "-I$raylibRoot/include" @sources build/music-raylib.o "-L$raylibRoot/lib" -o tetris-raylib.exe -lraylib -lopengl32 -lgdi32 -lwinmm
    if ($LASTEXITCODE -ne 0) { throw 'Build failed. Close tetris-raylib.exe before rebuilding.' }
    Write-Host 'Built tetris-raylib.exe. Run .\tetris-raylib.exe to play.'
} finally {
    Pop-Location
}
