// Fake audio methods count effects without playing sounds during tests.
#include "../src/Application.h"
#include <iostream>
#include <memory>
#include <stdexcept>

int loopCalls = 0, deathCalls = 0, stopCalls = 0;
MusicPlayer::~MusicPlayer() { stop(); }
bool MusicPlayer::isAvailable(MusicTrack) { return true; }
void MusicPlayer::playLoop() { ++loopCalls; }
void MusicPlayer::playGameOver() { ++deathCalls; }
void MusicPlayer::stop() { ++stopCalls; }

struct State { int overFrames = 0; int frames = 0; };
class DropInput : public IInput {
    State& state_;
public:
    explicit DropInput(State& state) : state_(state) {}
    std::vector<Action> pollActions() override {
        if (state_.frames > 100) throw std::runtime_error("Never reached game over.");
        if (state_.overFrames >= 4) return {Action::Quit};
        return {Action::HardDrop};
    }
};
class Observe : public IRenderer {
    State& state_;
public:
    explicit Observe(State& state) : state_(state) {}
    void render(const Game& game) override {
        ++state_.frames;
        if (game.status() == GameStatus::GameOver) ++state_.overFrames;
    }
};
int main() {
    for (bool enabled : {true, false}) {
        loopCalls = deathCalls = stopCalls = 0;
        State state;
        GameSettings settings;
        settings.musicEnabled = enabled;
        {
            Application app(std::make_unique<DropInput>(state), std::make_unique<Observe>(state),
                            std::make_unique<MusicPlayer>(), settings);
            app.run();
        }
        if (state.overFrames != 4 || deathCalls != (enabled ? 1 : 0)
            || (enabled ? loopCalls == 0 : loopCalls != 0))
            throw std::runtime_error("Wrong audio transition or mute behavior.");
        if (enabled && stopCalls == 0) throw std::runtime_error("Quit did not stop audio.");
    }
    std::cout << "Passed: one death sound on game over, no repeats, mute, and quit cleanup.\n";
}
