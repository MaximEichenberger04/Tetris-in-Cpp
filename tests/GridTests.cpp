#include "../src/core/Grid.h"
#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>

void require(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

template <typename Exception, typename Function>
void expectThrow(Function operation) {
    try { operation(); }
    catch (const Exception&) { return; }
    throw std::runtime_error("Expected exception was not thrown.");
}

struct Tracked {
    inline static int alive = 0;
    Tracked() { ++alive; }
    Tracked(const Tracked&) { ++alive; }
    Tracked& operator=(const Tracked&) = default;
    ~Tracked() { --alive; }
};

int main() {
    Grid<int> grid(3, 2, 7);
    require(grid.width() == 3 && grid.height() == 2, "Wrong dimensions.");
    for (std::size_t y = 0; y < 2; ++y)
        for (std::size_t x = 0; x < 3; ++x)
            require(grid.at(x, y) == 7, "Wrong initial value.");

    grid.at(2, 1) = 42;
    const Grid<int>& view = grid;
    require(view.at(2, 1) == 42 && view.at(1, 1) == 7 && view.at(2, 0) == 7,
            "Cell access changed another cell.");
    expectThrow<std::out_of_range>([&] { grid.at(3, 0); });
    expectThrow<std::out_of_range>([&] { view.at(0, 2); });
    expectThrow<std::invalid_argument>([] { Grid<int> invalid(0, 2); });
    expectThrow<std::invalid_argument>([] { Grid<int> invalid(2, 0); });
    expectThrow<std::length_error>([] {
        Grid<int> invalid(std::numeric_limits<std::size_t>::max(), 2);
    });

    Grid<int> copy(grid);
    copy.at(2, 1) = 99;
    require(grid.at(2, 1) == 42, "Copy constructor shares storage.");
    Grid<int> assigned(1, 1, 0);
    assigned = grid;
    assigned.at(0, 0) = 88;
    require(assigned.width() == 3 && assigned.height() == 2
            && assigned.at(2, 1) == 42 && grid.at(0, 0) == 7,
            "Copy assignment failed or shares storage.");
    assigned = assigned;
    require(assigned.at(0, 0) == 88, "Self-copy lost contents.");

    const int* originalStorage = &grid.at(0, 0);
    Grid<int> moved(std::move(grid));
    require(&moved.at(0, 0) == originalStorage && moved.at(2, 1) == 42,
            "Move constructor did not transfer storage.");
    require(grid.width() == 0 && grid.height() == 0, "Moved-from grid is not empty.");
    expectThrow<std::out_of_range>([&] { grid.at(0, 0); });
    grid.fill(1); // Empty moved-from objects must remain safe to use.
    Grid<int> emptyCopy(grid);
    require(emptyCopy.width() == 0 && emptyCopy.height() == 0, "Empty copy failed.");

    Grid<int> destination(2, 2, -1);
    destination = std::move(moved);
    require(&destination.at(0, 0) == originalStorage && destination.at(2, 1) == 42,
            "Move assignment did not transfer contents.");
    require(moved.width() == 0 && moved.height() == 0, "Move assignment source not empty.");
    Grid<int>& sameDestination = destination;
    destination = std::move(sameDestination); // Deliberately exercise self-move.
    require(destination.at(2, 1) == 42, "Self-move lost contents.");
    grid = destination; // Reuse a moved-from object.
    grid.fill(3);
    for (std::size_t y = 0; y < grid.height(); ++y)
        for (std::size_t x = 0; x < grid.width(); ++x)
            require(grid.at(x, y) == 3, "Fill did not reach every cell.");
    require(destination.at(2, 1) == 42, "Reused grid shares storage.");

    {
        Grid<Tracked> first(2, 3);
        require(Tracked::alive == 6, "Wrong element lifetime count.");
        Grid<Tracked> second(first);
        require(Tracked::alive == 12, "Copy did not create separate elements.");
        Grid<Tracked> third(std::move(second));
        require(Tracked::alive == 12, "Move unexpectedly copied elements.");
        first = std::move(third);
        require(Tracked::alive == 6, "Move assignment did not release old elements.");
    }
    require(Tracked::alive == 0, "Elements remained alive after destruction.");
    std::cout << "Passed: Grid indexing, bounds, copy/move, self-assignment and lifetimes.\n";
}
