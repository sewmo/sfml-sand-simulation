#pragma once

#include "Constants.hpp"
#include "Grid.hpp"

class ImmovableSolid {
    public:
        virtual void updateImmovableSolid(Grid& grid, int x, int y);

    protected:
        int hardness; // Determines how fast this material gets destroyed by acid
};