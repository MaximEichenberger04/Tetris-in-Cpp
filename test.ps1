$ErrorActionPreference = 'Stop'
$toolchain = 'C:/raylib/w64devkit'
Push-Location $PSScriptRoot
try {
    New-Item -ItemType Directory -Force -Path build | Out-Null
    $core = @('src/core/Board.cpp', 'src/core/Piece.cpp', 'src/core/PieceGenerator.cpp', 'src/core/Game.cpp')
    foreach ($test in @('GridTests', 'BoardTests', 'GameTests', 'PieceGeneratorTests', 'ApplicationTests', 'RaylibFrontendTests', 'MenuTests', 'AudioTransitionTests')) {
        $sources = @("tests/$test.cpp") + $core
        $extra = @()
        if ($test -eq 'AudioTransitionTests') { $sources += 'src/Application.cpp' }
        if ($test -eq 'ApplicationTests') {
            $sources += @('src/Application.cpp', 'src/platform/terminal/MusicPlayer.cpp')
            $extra += '-lwinmm'
        }
        if ($test -eq 'RaylibFrontendTests') {
            $sources += @('src/platform/raylib/RaylibRenderer.cpp', 'src/platform/raylib/RaylibInput.cpp')
            $extra += "-I$toolchain/include"
        }
        if ($test -eq 'MenuTests') {
            $sources += 'src/platform/raylib/RaylibMenu.cpp'
            $extra += "-I$toolchain/include"
        }
        & "$toolchain/bin/g++.exe" -std=c++17 -Wall -Wextra -pedantic @sources -o "build/$test.exe" @extra
        if ($LASTEXITCODE -ne 0) { throw "Compilation failed: $test" }
        & ".\build\$test.exe"
        if ($LASTEXITCODE -ne 0) { throw "Test failed: $test" }
    }
    Write-Host 'All eight test programs passed.'
} finally {
    Pop-Location
}
