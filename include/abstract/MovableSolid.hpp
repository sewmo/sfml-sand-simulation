#pragma once

#include "Constants.hpp"
#include "Grid.hpp"

class MovableSolid {
    public:
        virtual void updateMovableSolid(Grid& grid, int x, int y);

    protected:
        int gravity; // How many cells can it traverse vertically
        bool isFreeFalling;
};