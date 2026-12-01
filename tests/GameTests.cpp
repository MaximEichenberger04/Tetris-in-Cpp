#include "../src/core/Game.h"

#include <iostream>
#include <limits>
#include <stdexcept>

void require(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

bool samePiece(const Piece& a, const Piece& b) {
    if (a.type() != b.type() || a.position().x != b.position().x
        || a.position().y != b.position().y) {
        return false;
    }
    for (std::size_t y = 0; y < a.shape().height(); ++y) {
        for (std::size_t x = 0; x < a.shape().width(); ++x) {
            if (a.shape().at(x, y) != b.shape().at(x, y)) {
                return false;
            }
        }
    }
    return true;
}

bool sameBoard(const Board& a, const Board& b) {
    for (std::size_t y = 0; y < a.height(); ++y) {
        for (std::size_t x = 0; x < a.width(); ++x) {
            if (a.cells().at(x, y) != b.cells().at(x, y)) {
                return false;
            }
        }
    }
    return true;
}

int main() {
    {
        Game game;
        const Piece original = game.activePiece();
        game.handleAction(Action::MoveLeft);
        require(game.activePiece().position().x == 2, "Left action failed.");
        game.handleAction(Action::MoveRight);
        require(samePiece(game.activePiece(), original), "Right action failed.");
        Piece rotated = original;
        rotated.rotateClockwise();
        game.handleAction(Action::Rotate);
        require(samePiece(game.activePiece(), rotated), "Rotate must not also drop.");
        game.handleAction(Action::Quit);
        require(samePiece(game.activePiece(), rotated), "Quit should be left to Application.");
        game.handleAction(Action::SoftDrop);
        require(game.activePiece().position().y == 1, "Soft drop action failed.");
    }
    {
        Game game;
        game.update(-1.0);
        game.update(0.0);
        game.update(std::numeric_limits<double>::quiet_NaN());
        game.update(std::numeric_limits<double>::infinity());
        game.update(0.25);
        require(game.activePiece().position().y == 0, "Gravity fired too early.");
        game.update(0.25);
        require(game.activePiece().position().y == 1, "Gravity did not accumulate time.");
        game.update(1.1);
        require(game.activePiece().position().y == 3, "Gravity did not catch up.");
        game.update(0.41);
        require(game.activePiece().position().y == 4, "Gravity lost fractional time.");
    }
    for (Action action : {Action::HardDrop, Action::SoftDrop}) {
        Game game;
        game.update(0.4);
        Piece landing = game.activePiece();
        while (true) {
            Piece candidate = landing;
            candidate.move(0, 1);
            if (!game.board().canPlace(candidate)) break;
            landing = candidate;
        }
        Board expected = game.board();
        expected.lockPiece(landing);
        expected.clearFullRows();
        if (action == Action::SoftDrop) {
            while (game.tryMove(0, 1)) {}
        }
        game.handleAction(action);
        require(sameBoard(game.board(), expected), "Drop must lock exactly one piece.");
        require(game.activePiece().position().y == 0, "Drop must spawn the next piece.");
        game.update(0.2);
        require(game.activePiece().position().y == 0, "Spawn did not reset timer.");
        game.update(0.31);
        require(game.activePiece().position().y == 1, "New piece gravity failed.");
    }
    {
        Game game;
        game.update(100.0);
        require(game.activePiece().position().y == 0,
                "Large delta must not fall through multiple pieces.");
        int occupied = 0;
        for (std::size_t y = 0; y < game.board().height(); ++y) {
            for (std::size_t x = 0; x < game.board().width(); ++x) {
                occupied += game.board().cells().at(x, y) != Cell::Empty;
            }
        }
        require(occupied == 4, "Gravity must lock exactly one piece before resetting.");
    }
    // Assertions below hold regardless of the randomly chosen first type.
    for (int run = 0; run < 50; ++run) {
        Game game;
        require(game.board().width() == 10 && game.board().height() == 20,
                "Wrong board dimensions.");
        require(game.status() == GameStatus::Running && game.score() == 0,
                "Wrong starting state.");
        require(game.activePiece().position().x == 3
                && game.activePiece().position().y == 0, "Wrong spawn position.");
        require(game.board().canPlace(game.activePiece()), "Invalid spawn.");

        const Piece original = game.activePiece();
        require(game.tryMove(-1, 0), "Initial left move should fit.");
        require(game.tryMove(1, 0), "Initial right move should fit.");
        require(samePiece(original, game.activePiece()), "Move did not reverse.");

        for (int rotation = 0; rotation < 4; ++rotation) {
            require(game.tryRotate(), "Rotation at spawn should fit.");
        }
        require(samePiece(original, game.activePiece()),
                "Four rotations should restore the original piece.");

        for (int step = 0; step < 20 && game.tryMove(-1, 0); ++step) {}
        const Piece atWall = game.activePiece();
        require(!game.tryMove(-1, 0), "Piece escaped through the left wall.");
        require(samePiece(atWall, game.activePiece()), "Rejected move changed piece.");

        Piece rotated = atWall;
        rotated.rotateClockwise();
        const bool fits = game.board().canPlace(rotated);
        require(game.tryRotate() == fits, "Rotation ignored collision check.");
        require(samePiece(fits ? rotated : atWall, game.activePiece()),
                "Wrong state after rotation near wall.");

        for (int step = 0; step < 25 && game.tryMove(0, 1); ++step) {}
        const Piece atFloor = game.activePiece();
        require(!game.tryMove(0, 1), "Piece escaped through the floor.");
        require(samePiece(atFloor, game.activePiece()), "Rejected fall changed piece.");

        // Movement alone must not write the active piece into settled cells.
        for (std::size_t y = 0; y < game.board().height(); ++y) {
            for (std::size_t x = 0; x < game.board().width(); ++x) {
                require(game.board().cells().at(x, y) == Cell::Empty,
                        "Movement modified settled cells.");
            }
        }
    }
    for (int run = 0; run < 50; ++run) {
        Game game;
        const int startY = game.activePiece().position().y;
        require(game.stepDown(), "First downward step should succeed.");
        require(game.activePiece().position().y == startY + 1,
                "Downward step should increase y by one.");

        // Keep dropping in the center until the spawn area is blocked.
        for (int piece = 0; piece < 60 && game.status() == GameStatus::Running; ++piece) {
            for (int step = 0; step < 25 && game.tryMove(0, 1); ++step) {}
            Board expected = game.board();
            expected.lockPiece(game.activePiece());
            const int rows = expected.clearFullRows();
            const int expectedScore = game.score() + rows * 100;

            require(!game.stepDown(), "Blocked downward step should lock.");
            require(sameBoard(game.board(), expected), "Incorrect board after locking.");
            require(game.score() == expectedScore, "Incorrect score after locking.");
            require(game.activePiece().position().x == 3
                    && game.activePiece().position().y == 0,
                    "Next piece was not positioned at spawn.");
            require((game.status() == GameStatus::Running)
                    == game.board().canPlace(game.activePiece()),
                    "Game-over status must match spawn collision.");
        }

        require(game.status() == GameStatus::GameOver, "Stacking should reach game over.");
        const Board finalBoard = game.board();
        const Piece finalPiece = game.activePiece();
        const int finalScore = game.score();
        require(!game.stepDown() && !game.tryMove(1, 0) && !game.tryRotate(),
                "Actions must be rejected after game over.");
        game.handleAction(Action::HardDrop);
        game.handleAction(Action::SoftDrop);
        game.update(10.0);
        require(sameBoard(game.board(), finalBoard)
                && samePiece(game.activePiece(), finalPiece)
                && game.score() == finalScore, "Game-over state changed.");
    }
    std::cout << "Passed: actions, gravity timing, drops, movement/rotation and 50 game-over runs.\n";
}
