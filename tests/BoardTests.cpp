#include "../src/core/Board.h"
#include <iostream>
#include <stdexcept>

void require(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

void lock(Board& board, TetrominoType type, int x, int y) {
    Piece piece(type);
    piece.setPosition({x, y});
    require(board.canPlace(piece), "Test setup piece does not fit.");
    board.lockPiece(piece);
}

void requireEmpty(const Board& board) {
    for (std::size_t y = 0; y < board.height(); ++y)
        for (std::size_t x = 0; x < board.width(); ++x)
            require(board.cells().at(x, y) == Cell::Empty, "Expected an empty board.");
}

int main() {
    const Piece j(TetrominoType::J);
    const Piece l(TetrominoType::L);
    require(j.shape().at(0, 0) && !j.shape().at(2, 0), "J must have its upper square on the left.");
    require(l.shape().at(2, 0) && !l.shape().at(0, 0), "L must have its upper square on the right.");
    Board board(4, 6);
    require(board.width() == 4 && board.height() == 6, "Wrong board dimensions.");
    requireEmpty(board);
    require(board.clearFullRows() == 0, "Empty board cleared rows.");
    Piece line(TetrominoType::I);
    line.setPosition({0, -1});
    require(board.canPlace(line), "Empty padding may lie above the board.");
    line.setPosition({0, -2});
    require(!board.canPlace(line), "Occupied squares above top were accepted.");
    line.setPosition({-1, 0});
    require(!board.canPlace(line), "Left boundary ignored.");
    line.setPosition({1, 0});
    require(!board.canPlace(line), "Right boundary ignored.");
    line.setPosition({0, 5});
    require(!board.canPlace(line), "Floor boundary ignored.");
    bool rejected = false;
    try { board.lockPiece(line); }
    catch (const std::invalid_argument&) { rejected = true; }
    require(rejected, "Invalid locking must throw.");
    requireEmpty(board); // Invalid locking must be atomic.

    line.setPosition({0, 4});
    board.lockPiece(line);
    require(!board.canPlace(line), "Overlap with settled cells was accepted.");
    for (std::size_t x = 0; x < 4; ++x)
        require(board.cells().at(x, 5) == Cell::I, "Locked type was not preserved.");
    require(board.clearFullRows() == 1, "Expected one row cleared.");
    requireEmpty(board);

    // Adjacent full rows: upper O blocks must move down by two rows.
    Board adjacent(4, 6);
    lock(adjacent, TetrominoType::O, -1, 0);
    lock(adjacent, TetrominoType::I, 0, 3);
    lock(adjacent, TetrominoType::I, 0, 4);
    require(adjacent.clearFullRows() == 2, "Adjacent rows were skipped.");
    for (std::size_t y = 0; y < 6; ++y)
        for (std::size_t x = 0; x < 4; ++x) {
            const Cell expected = (x < 2 && (y == 2 || y == 3)) ? Cell::O : Cell::Empty;
            require(adjacent.cells().at(x, y) == expected, "Incorrect adjacent-row shift.");
        }
    require(adjacent.clearFullRows() == 0, "Partial rows must not clear.");

    // Separated full rows, including one above a partial row.
    Board separated(4, 8);
    lock(separated, TetrominoType::O, -1, 3);
    lock(separated, TetrominoType::I, 0, 1); // Board row 2.
    lock(separated, TetrominoType::I, 0, 6); // Board row 7.
    require(separated.clearFullRows() == 2, "Separated full rows were not cleared.");
    for (std::size_t y = 0; y < 8; ++y)
        for (std::size_t x = 0; x < 4; ++x) {
            const Cell expected = (x < 2 && (y == 4 || y == 5)) ? Cell::O : Cell::Empty;
            require(separated.cells().at(x, y) == expected, "Partial rows shifted incorrectly.");
        }

    Board full(4, 4);
    for (int y = -1; y < 3; ++y) lock(full, TetrominoType::I, 0, y);
    require(full.clearFullRows() == 4, "Expected four rows, including the top row.");
    requireEmpty(full);
    std::cout << "Passed: Board boundaries, collisions, locking and row clearing/shifting.\n";
}
