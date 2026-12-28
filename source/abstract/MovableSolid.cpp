#include "abstract/MovableSolid.hpp"

void MovableSolid::updateMovableSolid(Grid& grid, int x, int y) {
    if (y + 1 < CELLS_HEIGHT) {
        // Gravity / Downwards Movement
        if (grid.isCellEmpty(x, y + 1)) {
            for (int i = 1; i <= gravity; i++) {
                if (!grid.isCellInBounds(x, y + i) || !grid.isCellEmpty(x, y + i)) {
                    if (i != 1) { grid.swapCells(x, y, x, y + i - 1); isFreeFalling = true; return; }
                }
                if (i == gravity && grid.isCellInBounds(x, y + i) && grid.isCellEmpty(x, y + i) ) {
                    grid.swapCells(x, y, x, y + i);
                    isFreeFalling = true;
                    return;
                }
            }
        } else {
            // Down-Left Movement / Down-Right Movement
            int dir = (rand() % 2 == 0) ? -1 : 1;
            if (x > 0 && x < CELLS_WIDTH - 1 && grid.isCellEmpty(x + dir, y + 1)) {
                grid.swapCells(x, y, x + dir, y + 1);
                isFreeFalling = true;
                return;
            }
        }
    }

    isFreeFalling = false;
}