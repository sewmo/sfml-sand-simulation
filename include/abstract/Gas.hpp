#pragma once

#include "Constants.hpp"
#include "Grid.hpp"

class Gas {
    public:
        virtual void updateGas(Grid& grid, int x, int y);

    protected:
        void handleSidewaysMovement(Grid& grid, int x, int y);
        int gravity; // Acts in reverse
        int dispersionRate; 
};