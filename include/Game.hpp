#pragma once

#include "Grid.hpp"
#include "Cell.hpp"
#include "Constants.hpp"
#include "Button.hpp"
#include <vector>

class Game {
    public:
        void run();

    private:
        sf::Color getColor(CState s, int i);
        void handleOutlines(std::vector<ButtonSet>& buttons, Button& currButton);
        void handleButtonClick(std::vector<ButtonSet>& buttonSet, ButtonSet& b, Grid& grid, sf::RectangleShape& drawIndicator);
        void handleDrawIndicator(sf::RectangleShape& drawIndicator);
        
        CState drawState = CState::SAND;
        int DRAW_MULTIPLIER = 10;
        int DRAW_RANDOMNESS = 5;
        bool buttonHovered = true;
};

