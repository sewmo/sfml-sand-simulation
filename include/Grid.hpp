#pragma once

#include "Cell.hpp"
#include <vector>

class Grid {
    public:
        Grid(const int w, const int h);
        
        std::vector<Cell> getNeighbors(int x, int y);
        Cell& getCell(int x, int y);
        void resetCells(const int w, const int h);
        void setCell(int x, int y, const Cell& c);
        void swapCells(int x1, int y1, int x2, int y2);
        bool isCellEmpty(int x, int y);
        bool isCellA(int x, int y, CState s);
        bool isCellInBounds(int x, int y);
    
    private:
        Cell& at(int x, int y);
        std::vector<Cell> cells;
};