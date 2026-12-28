#pragma once

#include "Constants.hpp"
#include "Grid.hpp"
#include "abstract/MovableSolid.hpp"

class Sand: public MovableSolid {
    public:
        Sand() {
            gravity = 5;
        }
};