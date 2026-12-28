#pragma once

#include "Constants.hpp"
#include "Grid.hpp"
#include "abstract/Liquid.hpp"

class Water: public Liquid {
    public:
        Water() {
            gravity = 5;
            dispersionRate = 3; 
        }
};