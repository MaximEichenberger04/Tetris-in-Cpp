#include "../src/Application.h"
#include <iostream>
#include <memory>
#include <stdexcept>

struct Observations { int frames = 0; };

class ScriptedInput : public IInput {
    int frame_ = 0;
public:
    std::vector<Action> pollActions() override {
        switch (frame_++) {
            case 0: return {Action::MoveLeft};
            case 1: return {Action::HardDrop};
            default: return {Action::Quit};
        }
    }
};

class CheckingRenderer : public IRenderer {
    Observations& observations_;
public:
    explicit CheckingRenderer(Observations& observations) : observations_(observations) {}
    void render(const Game& game) override {
        int occupied = 0;
        for (std::size_t y = 0; y < game.board().height(); ++y) {
            for (std::size_t x = 0; x < game.board().width(); ++x) {
                occupied += game.board().cells().at(x, y) != Cell::Empty;
            }
        }
        if (observations_.frames == 0) {
            if (game.activePiece().position().x != 2 || occupied != 0)
                throw std::runtime_error("Application did not apply left action.");
        } else if (occupied != 4 || game.activePiece().position().y != 0) {
            throw std::runtime_error("Application did not apply hard drop.");
        }
        ++observations_.frames;
    }
};

int main() {
    Observations observations;
    Application app(std::make_unique<ScriptedInput>(),
                    std::make_unique<CheckingRenderer>(observations));
    app.run();
    if (observations.frames != 2) throw std::runtime_error("Quit did not stop loop.");
    std::cout << "Passed: application movement, hard drop, rendering and quit.\n";
}
