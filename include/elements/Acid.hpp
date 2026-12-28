#pragma once

#include "Constants.hpp"
#include "Grid.hpp"
#include "abstract/Liquid.hpp"

class Acid: public Liquid {
    public:
        Acid() {
            gravity = 5;
            dispersionRate = 2;
        }

        void updateLiquid(Grid& grid, int x, int y) override;

    private:
        void corrode(Grid&, int x, int y);
        int destructionChance = 50; // 1 in X 
        int deathChance = 10; // Chance of the cell to die after corroding (1 in X)
};