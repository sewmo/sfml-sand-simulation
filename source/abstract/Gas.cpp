#include "abstract/Gas.hpp"

void Gas::updateGas(Grid& grid, int x, int y) {
    if (y - 1 >= 0) {
        // Inverted Gravity Movement
        if (grid.isCellEmpty(x, y - 1)) {
            for (int i = 1; i <= gravity; i++) {
                if (!grid.isCellInBounds(x, y - i) || !grid.isCellEmpty(x, y - i)) {
                    if (i != 1) { grid.swapCells(x, y, x, y - i + 1); return; }
                }
                if (i == gravity && grid.isCellInBounds(x, y - i) && grid.isCellEmpty(x, y - i)) {
                    grid.swapCells(x, y, x, y - i);
                    return;
                }
            }
        } else {
            // Down-Up Movement / Down-Up Movement
            int dir = (rand() % 2 == 0) ? -1 : 1;
            if (x > 0 && x < CELLS_WIDTH - 1 && grid.isCellEmpty(x + dir, y - 1)) {
                grid.swapCells(x, y, x + dir, y - 1);
                return;
            }
        }
    }

    handleSidewaysMovement(grid, x, y);

}

void Gas::handleSidewaysMovement(Grid& grid, int x, int y) {
    // Sideways Movement
    int dir = (rand() % 2 == 0) ? -1 : 1;
    for (int j = 0; j < dispersionRate; j++) {

        if (grid.isCellInBounds(x + dir, y) && grid.isCellEmpty(x + dir, y)) {
            if (dir < 0) { dir--; } else { dir++; }

        } else if (!grid.isCellInBounds(x + dir, y) || !grid.isCellEmpty(x + dir, y)) {
            if (dir < 0) { grid.swapCells(x, y, x + dir + 1, y); } else { grid.swapCells(x, y, x + (dir - 1), y); }
            return;
        }

        if (j == dispersionRate - 1 && grid.isCellInBounds(x + dir, y) && grid.isCellEmpty(x + dir, y)) {
            grid.swapCells(x, y, x + dir, y);
            return;
        }
    }
}