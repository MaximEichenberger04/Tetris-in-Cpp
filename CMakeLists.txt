cmake_minimum_required(VERSION 3.16)
project(Tetris LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(tetris_core
    src/core/Board.cpp src/core/Piece.cpp
    src/core/PieceGenerator.cpp src/core/Game.cpp)
target_include_directories(tetris_core PUBLIC src)

if(WIN32)
    enable_language(RC)
    add_library(tetris_audio src/platform/terminal/MusicPlayer.cpp)
    target_link_libraries(tetris_audio PUBLIC winmm)
    set_source_files_properties(assets/music.rc PROPERTIES
        OBJECT_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/assets/tetris_soundtrack_30pct.wav;${CMAKE_CURRENT_SOURCE_DIR}/assets/cloud_60pct.wav;${CMAKE_CURRENT_SOURCE_DIR}/assets/8bit-upbeat-1_30pct.wav;${CMAKE_CURRENT_SOURCE_DIR}/assets/game-over_30pct.wav")
    add_executable(tetris src/main.cpp src/Application.cpp
        assets/music.rc
        src/platform/terminal/TerminalInput.cpp
        src/platform/terminal/TerminalRenderer.cpp)
    target_include_directories(tetris PRIVATE assets)
    target_link_libraries(tetris PRIVATE tetris_core tetris_audio)
endif()

option(TETRIS_BUILD_RAYLIB "Build the Windows graphical frontend" OFF)
set(RAYLIB_ROOT "C:/raylib/w64devkit" CACHE PATH "Raylib toolchain root")
if(WIN32 AND TETRIS_BUILD_RAYLIB)
    find_path(RAYLIB_INCLUDE_DIR raylib.h HINTS "${RAYLIB_ROOT}/include" REQUIRED)
    find_library(RAYLIB_LIBRARY NAMES raylib HINTS "${RAYLIB_ROOT}/lib" REQUIRED)
    add_executable(tetris-raylib src/main_raylib.cpp src/Application.cpp
        src/platform/raylib/RaylibMenu.cpp
        src/platform/raylib/RayLibWindow.cpp
        src/platform/raylib/RaylibRenderer.cpp
        src/platform/raylib/RaylibInput.cpp assets/music.rc)
    target_include_directories(tetris-raylib PRIVATE "${RAYLIB_INCLUDE_DIR}" assets)
    target_link_libraries(tetris-raylib PRIVATE tetris_core tetris_audio
        "${RAYLIB_LIBRARY}" opengl32 gdi32)
endif()

include(CTest)
if(BUILD_TESTING)
    foreach(test_name IN ITEMS GridTests BoardTests GameTests PieceGeneratorTests)
        add_executable(${test_name} tests/${test_name}.cpp)
        target_link_libraries(${test_name} PRIVATE tetris_core)
        add_test(NAME ${test_name} COMMAND ${test_name})
    endforeach()
    if(WIN32)
        add_executable(ApplicationTests tests/ApplicationTests.cpp src/Application.cpp)
        target_link_libraries(ApplicationTests PRIVATE tetris_core tetris_audio)
        add_test(NAME ApplicationTests COMMAND ApplicationTests)
        add_executable(AudioTransitionTests tests/AudioTransitionTests.cpp src/Application.cpp)
        target_link_libraries(AudioTransitionTests PRIVATE tetris_core)
        add_test(NAME AudioTransitionTests COMMAND AudioTransitionTests)
    endif()
    if(WIN32 AND TETRIS_BUILD_RAYLIB)
        add_executable(RaylibFrontendTests tests/RaylibFrontendTests.cpp
            src/platform/raylib/RaylibRenderer.cpp src/platform/raylib/RaylibInput.cpp)
        target_include_directories(RaylibFrontendTests PRIVATE "${RAYLIB_INCLUDE_DIR}")
        # Tests supply their own drawing/input stubs, so do not link raylib here.
        target_link_libraries(RaylibFrontendTests PRIVATE tetris_core)
        add_test(NAME RaylibFrontendTests COMMAND RaylibFrontendTests)
        add_executable(MenuTests tests/MenuTests.cpp src/platform/raylib/RaylibMenu.cpp)
        target_include_directories(MenuTests PRIVATE "${RAYLIB_INCLUDE_DIR}")
        target_link_libraries(MenuTests PRIVATE tetris_core)
        add_test(NAME MenuTests COMMAND MenuTests)
    endif()
endif()
