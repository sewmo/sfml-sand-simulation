#include "elements/Smoke.hpp"

void Smoke::updateGas(Grid& grid, int x, int y) {
    handleSmokeDestruction(grid, x, y);
    Gas::updateGas(grid, x, y);
}

void Smoke::handleSmokeDestruction(Grid& grid, int x, int y) {
    bool smokeDestructionFactor = (rand() % smokeDestructionChance == 0);
    if (smokeDestructionFactor) {
        grid.getCell(x, y).state = CState::NONE;
    }
}