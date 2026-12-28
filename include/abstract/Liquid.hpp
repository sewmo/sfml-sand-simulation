#pragma once

#include "Constants.hpp"
#include "Grid.hpp"

class Liquid {
    public:
        virtual void updateLiquid(Grid& grid, int x, int y);

    protected:
        virtual void handleSidewaysMovement(Grid& grid, int x, int y);
        int gravity; // How many cells can it traverse vertically
        int dispersionRate; // How many cells can it traverse horizontally
};