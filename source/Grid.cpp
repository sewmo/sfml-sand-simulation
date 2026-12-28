#include "Grid.hpp"
#include "Constants.hpp"

Grid::Grid(const int w, const int h) {
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            Cell cell = { CState::NONE };
            cells.push_back(cell);
        }
    }
}

Cell& Grid::getCell(int x, int y) {
    if (!isCellInBounds(x, y)) {
        throw std::out_of_range("Invalid coordinates.");
    }
    return at(x, y);
}

void Grid::swapCells(int x1, int y1, int x2, int y2) {
    CState s = at(x1, y1).state;
    at(x1, y1).state = at(x2, y2).state;
    at(x2, y2).state = s;
}

void Grid::setCell(int x, int y, const Cell& c) {
    if (isCellInBounds(x, y)) {
        at(x, y).state = c.state;
    }
}

void Grid::resetCells(const int w, const int h) {
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            at(x, y).state = CState::NONE;
        }
    }
}

Cell& Grid::at(int x, int y) {
    return cells[y * CELLS_WIDTH + x];
}

bool Grid::isCellA(int x, int y, CState s) {
    return at(x, y).state == s;
}

bool Grid::isCellEmpty(int x, int y) {
    return at(x, y).state == CState::NONE;
}

bool Grid::isCellInBounds(int x, int y) {
    return x >= 0 && x < CELLS_WIDTH && y >= 0 && y < CELLS_HEIGHT;
}

