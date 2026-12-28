#pragma once

#include "Constants.hpp"
#include "Grid.hpp"
#include "abstract/Gas.hpp"

class Smoke: public Gas {
    public:
        Smoke() {
            gravity = 5;
            dispersionRate = 20;
        }

        void updateGas(Grid& grid, int x, int y) override;

    private:
        void handleSmokeDestruction(Grid& grid, int x, int y);
        int smokeDestructionChance = 500; // 1 in X
};