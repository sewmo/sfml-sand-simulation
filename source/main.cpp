#include "Game.hpp"
#include <iostream>

// TO-DO:
// 1. Convert the grid to a 2d vector where all the indices hold element objects with distinct properties.
// 2. Add velocity and make movable solids maintain that velocity when hitting the ground.
// 3. Inertial resistance is the tendency for movable solids to stand still unless acted upon by another solid. 
//    A solid will not move diagonally if it is resting for more than 2 frames, it will only move diagonally when it detects another element 
//    in its vicinity.
// 4. Movable solids can submerge in water.
// 5. Multi-threading and chunks optimization.
// 6. Elements can be drawn between mouse locations frame to frame.
// 7. Resizable brush via scroll wheel.
// 8. Spout mechanic where elements can be created without having to click with the mouse. Elements will be created at a constant rate.

// Acid will delete itself after it has corroded enough elements.
// Add inertial resistance and solids such as: dirt, coal, salt.
// Make water have the tendency to follow the path it has chosen. So if it has moved sideways to the right, it will have the tendency to continue doing so.
// Steam is a lighter colored version of smoke, that lasts less. It is made when using fire over water.
// Acid coming into contact with water or vice versa will result in either steam being made, or both the water cell being removed.
// Dispersion rates can act as viscosity. Make the honey material which has lower than 1 dispersion rate, by randomizing the chance of it moving sideways.
// Solid materials can have hardness. Acid burns through hard materials slower.
// Soluble materials dissolve in water.
// Movable solids can be submerged into water realistically. Fix the issue where this behaves weirdly.

// Movable Solids: dirt, coal, salt.
// Liquids: honey, lava, oil.
// Immovable Solids: tungsten, diamond, gold.
// Gases: steam, toxic gas (created from acid reaction).
// Other: fire, explosion.

int main()
{
    std::cout << "Simulation has started!" << std::endl;
    Game game;
    game.run();
    return 0;
}