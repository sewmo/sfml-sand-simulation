#include "Constants.hpp"
#include "Grid.hpp"
#include "elements/Acid.hpp"

void Acid::corrode(Grid& grid, int x, int y) {
    // Acid Destruction
    bool destructionFactor; bool deathFactor;
    for (int i = -1; i < 2; i++) {
        for (int m = -1; m < 2; m++) {
            destructionFactor = (rand() % destructionChance == 0);
            int nx = x + i;
            int ny = y + m;

            if (!grid.isCellInBounds(nx, ny)) {
                continue;
            }

            if (i != 0 && m != 0) {
                continue;
            }

            if (destructionFactor == true && grid.getCell(nx, ny).state != CState::ACID && grid.getCell(nx, ny).state != CState::NONE) {
                grid.setCell(nx, ny, { CState::NONE });
                deathFactor = (rand() % deathChance == 0);
                if (deathFactor) { grid.getCell(x, y).state = CState::NONE; }
            }
        }
    }
}

void Acid::updateLiquid(Grid& grid, int x, int y) {

    corrode(grid, x, y);
    Liquid::updateLiquid(grid, x, y);

}