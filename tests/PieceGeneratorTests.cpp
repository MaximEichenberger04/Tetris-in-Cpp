#include "../src/core/PieceGenerator.h"
#include "../src/core/Piece.h"

#include <iostream>
#include <set>
#include <stdexcept>

int main() {
    const std::set<TetrominoType> expected = {
        TetrominoType::I, TetrominoType::O, TetrominoType::T,
        TetrominoType::S, TetrominoType::Z, TetrominoType::J,
        TetrominoType::L
    };

    PieceGenerator generator;
    for (int bag = 0; bag < 100; ++bag) {
        std::set<TetrominoType> drawn;
        for (int draw = 0; draw < 7; ++draw) {
            const TetrominoType type = generator.next();
            drawn.insert(type);

            // The returned enum can directly construct a game piece.
            Piece piece(type);
            if (piece.type() != type) {
                throw std::runtime_error("Generated piece has the wrong type.");
            }
        }
        if (drawn != expected) {
            throw std::runtime_error("A bag must contain all seven types exactly once.");
        }
    }

    std::cout << "Passed: 100 complete bags and 700 piece constructions.\n";
}
