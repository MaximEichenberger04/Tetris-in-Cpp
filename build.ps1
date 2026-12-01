$ErrorActionPreference = 'Stop'
Push-Location $PSScriptRoot
try {
    New-Item -ItemType Directory -Path 'build' -Force | Out-Null
    & windres -I assets assets/music.rc -O coff -o build/music.o
    if ($LASTEXITCODE -ne 0) { throw 'Music resource compilation failed.' }

    $sources = @(
        'src/main.cpp', 'src/Application.cpp',
        'src/core/Board.cpp', 'src/core/Piece.cpp',
        'src/core/PieceGenerator.cpp', 'src/core/Game.cpp',
        'src/platform/terminal/TerminalInput.cpp',
        'src/platform/terminal/TerminalRenderer.cpp',
        'src/platform/terminal/MusicPlayer.cpp'
    )
    & g++ -std=c++17 -Wall -Wextra -pedantic @sources build/music.o -o tetris.exe -lwinmm
    if ($LASTEXITCODE -ne 0) { throw 'Build failed. Close the game before rebuilding.' }
    Write-Host 'Built tetris.exe with embedded music. Run .\tetris.exe to play.'
} finally {
    Pop-Location
}
