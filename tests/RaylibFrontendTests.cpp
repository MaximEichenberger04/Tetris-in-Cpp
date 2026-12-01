// Replace drawing/input calls with recordings to check the frontend without a GPU.
#include "../src/core/Game.h"
#include "../src/platform/raylib/RaylibRenderer.h"
#include "../src/platform/raylib/RaylibInput.h"
#include "raylib.h"
#include <iostream>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

struct DrawnCell { int x, y, width, height; Color color; };
std::vector<DrawnCell> rectangles;
std::vector<std::string> texts;
std::set<int> pressed, repeated;
bool closing = false;
int begins = 0, ends = 0;

void BeginDrawing() { ++begins; }
void EndDrawing() { ++ends; }
void ClearBackground(Color) {}
void DrawRectangle(int x, int y, int width, int height, Color color) {
    rectangles.push_back({x, y, width, height, color});
}
void DrawRectangleLines(int, int, int, int, Color) {}
void DrawText(const char* text, int, int, int, Color) { texts.emplace_back(text); }
bool WindowShouldClose() { return closing; }
bool IsKeyPressed(int key) { return pressed.count(key) != 0; }
bool IsKeyPressedRepeat(int key) { return repeated.count(key) != 0; }

void require(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

int main() {
    Game game;
    RaylibRenderer renderer;
    renderer.render(game);
    require(begins == 1 && ends == 1, "Frame must begin and end once.");
    require(rectangles.size() == 204, "Expected 200 board squares and four active blocks.");
    std::size_t overlay = 200;
    const Piece& piece = game.activePiece();
    for (std::size_t y = 0; y < piece.shape().height(); ++y) {
        for (std::size_t x = 0; x < piece.shape().width(); ++x) {
            if (!piece.shape().at(x, y)) continue;
            const auto& drawn = rectangles.at(overlay++);
            require(drawn.x == 321 + (piece.position().x + static_cast<int>(x)) * 32
                && drawn.y == 21 + (piece.position().y + static_cast<int>(y)) * 32,
                "Incorrect cell-to-pixel conversion.");
            require(drawn.width == 30 && drawn.height == 30, "Wrong cell size.");
        }
    }
    for (const auto& drawn : rectangles) {
        require(drawn.x >= 0 && drawn.y >= 0 && drawn.x + drawn.width <= 1200
                && drawn.y + drawn.height <= 700, "A block is outside the window.");
    }
    game.handleAction(Action::HardDrop);
    rectangles.clear();
    renderer.render(game);
    int colored = 0;
    for (std::size_t i = 0; i < 200; ++i) {
        const Color c = rectangles[i].color;
        colored += !(c.r == 35 && c.g == 38 && c.b == 48);
    }
    require(colored == 4, "Locked blocks were not drawn on the board.");
    for (int i = 0; i < 60 && game.status() == GameStatus::Running; ++i)
        game.handleAction(Action::HardDrop);
    require(game.status() == GameStatus::GameOver, "Expected game over.");
    rectangles.clear(); texts.clear();
    renderer.render(game);
    require(rectangles.size() == 200, "Invalid spawn must not overlay the final board.");
    bool gameOverText = false;
    for (const auto& text : texts) gameOverText |= text == "GAME OVER";
    require(gameOverText, "Missing game-over text.");

    RaylibInput input;
    require(input.pollActions().empty(), "Idle input should be empty.");
    pressed = {KEY_A, KEY_LEFT, KEY_W, KEY_SPACE};
    require(input.pollActions() == std::vector<Action>{Action::MoveLeft, Action::Rotate, Action::HardDrop},
            "Incorrect input mapping or duplicate movement.");
    pressed.clear(); repeated = {KEY_DOWN};
    require(input.pollActions() == std::vector<Action>{Action::SoftDrop}, "Key repeat failed.");
    pressed = {KEY_Q};
    require(input.pollActions() == std::vector<Action>{Action::Quit}, "Q must quit.");
    pressed.clear(); repeated.clear(); closing = true;
    require(input.pollActions() == std::vector<Action>{Action::Quit}, "Window close must quit.");
    std::cout << "Passed: drawing coordinates, settled blocks, game-over display and raylib input mapping.\n";
}
