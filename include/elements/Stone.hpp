#pragma once

#include "Constants.hpp"
#include "Grid.hpp"
#include "abstract/ImmovableSolid.hpp"

class Stone: public ImmovableSolid {
    public:
        Stone() {
            hardness = 10;
        }
};