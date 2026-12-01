// Script clicks without opening a window; verifies that selections survive Start.
#include "../src/platform/raylib/RaylibMenu.h"
#include "../src/core/Game.h"
#include "raylib.h"
#include <iostream>
#include <stdexcept>
#include <vector>

std::vector<Vector2> clicks;
std::size_t frame = 0;
bool WindowShouldClose() { return frame >= clicks.size(); }
bool IsMouseButtonPressed(int) { return true; }
Vector2 GetMousePosition() { return clicks.at(frame); }
bool CheckCollisionPointRec(Vector2 p, Rectangle r) {
    return p.x >= r.x && p.x < r.x + r.width && p.y >= r.y && p.y < r.y + r.height;
}
void BeginDrawing() {}
void EndDrawing() { ++frame; }
void ClearBackground(Color) {}
void DrawRectangleRec(Rectangle, Color) {}
void DrawText(const char*, int, int, int, Color) {}
void require(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}
void script(std::initializer_list<Vector2> steps) { clicks = steps; frame = 0; }

int main() {
    RaylibMenu menu(true);
    script({{730, 200}, {310, 300}, {310, 500}, {520, 400}, {520, 610}});
    require(menu.run(), "Start not accepted.");
    const auto& chosen = menu.settings();
    require(chosen.difficulty == Difficulty::Hard, "Hard selection lost.");
    require(chosen.randomizer == RandomizerMode::Independent, "Randomizer selection lost.");
    require(!chosen.musicEnabled && chosen.musicTrack == MusicTrack::Classic,
            "Music off should preserve chosen track.");

    RaylibMenu missing(false);
    script({{310, 500}, {520, 610}});
    require(missing.run() && missing.settings().musicTrack == MusicTrack::Custom,
            "Unavailable classic track must not be selectable.");
    RaylibMenu backToCustom(true);
    script({{310, 500}, {630, 500}, {520, 400}, {310, 400}, {520, 610}});
    require(backToCustom.run() && backToCustom.settings().musicEnabled
            && backToCustom.settings().musicTrack == MusicTrack::Custom,
            "Custom selection or music toggle failed.");
    RaylibMenu upbeat(true);
    script({{730, 500}, {520, 400}, {310, 500}, {520, 610}});
    require(upbeat.run() && !upbeat.settings().musicEnabled
            && upbeat.settings().musicTrack == MusicTrack::Upbeat,
            "Upbeat selection should survive muting; disabled tracks must ignore clicks.");
    RaylibMenu upbeatPlaying(true);
    script({{730, 500}, {520, 610}});
    require(upbeatPlaying.run() && upbeatPlaying.settings().musicEnabled
            && upbeatPlaying.settings().musicTrack == MusicTrack::Upbeat,
            "Start should preserve enabled Upbeat selection.");
    RaylibMenu closed;
    script({});
    require(!closed.run(), "Closing menu must not start game.");

    for (Difficulty difficulty : {Difficulty::Easy, Difficulty::Medium, Difficulty::Hard}) {
        GameSettings settings;
        settings.difficulty = difficulty;
        const double interval = difficulty == Difficulty::Easy ? 0.8
                              : difficulty == Difficulty::Medium ? 0.5 : 0.25;
        Game game(settings);
        game.update(interval * 0.9);
        require(game.activePiece().position().y == 0, "Selected difficulty fell too soon.");
        game.update(interval * 0.2);
        require(game.activePiece().position().y == 1, "Selected difficulty did not take effect.");
    }
    PieceGenerator independent(RandomizerMode::Independent);
    for (int i = 0; i < 1000; ++i) {
        Piece piece(independent.next()); // Constructor rejects invalid types.
        require(piece.shape().width() == 4, "Invalid independent piece.");
    }
    std::cout << "Passed: menu selections, absent track, cancel, difficulty speeds and independent types.\n";
}
