#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Window.hpp>

#include "Button.hpp"
#include "Constants.hpp"
#include "Game.hpp"
#include "Cell.hpp"
#include "Grid.hpp"
#include "elements/Sand.hpp"
#include "elements/Stone.hpp"
#include "elements/Water.hpp"
#include "elements/Acid.hpp"
#include "elements/Smoke.hpp"

#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <cmath>

void Game::run() {

    srand(time(nullptr));

    sf::RenderWindow window(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), WINDOW_NAME, sf::Style::Default);
    window.setFramerateLimit(60);
    sf::RectangleShape drawIndicator;
    sf::Image image;
    sf::Texture texture;
    sf::Sprite sprite;
    sf::Font font;
    font.loadFromFile(FONTS_PATH + "IntelOneMono-Regular.ttf");
    sf::Vector2i pixelPos;
    sf::Vector2f worldPos;

    bool cursorHidden = false;

    Grid grid(CELLS_WIDTH, CELLS_HEIGHT);
    Sand sand; Stone stone; Water water; Acid acid; Smoke smoke;

    drawIndicator.setSize(sf::Vector2f(DRAW_MULTIPLIER * 4, DRAW_MULTIPLIER * 4));
    drawIndicator.setOrigin(drawIndicator.getSize().x / 2.0f, drawIndicator.getSize().y / 2.0f);
    drawIndicator.setFillColor(sf::Color(0, 0, 0, 0));
    drawIndicator.setOutlineColor(OUTLINE_COLOR);

    image.create(CELLS_WIDTH, CELLS_HEIGHT, BLACK_COLOR);

    Button sandButton(sf::Vector2f(BUTTON_SIZE_SMALL, BUTTON_SIZE_SMALL),    YELLOW_COLOR,      sf::Vector2f(WINDOW_WIDTH - 50, 50),    "Sand", font, TEXT_SIZE_SMALL, BLACK_COLOR,   ButtonCategory::ELEMENT);
    Button waterButton(sf::Vector2f(BUTTON_SIZE_SMALL, BUTTON_SIZE_SMALL),   BLUE_COLOR,        sf::Vector2f(WINDOW_WIDTH - 50, 100),   "Water", font, TEXT_SIZE_SMALL, BLACK_COLOR,  ButtonCategory::ELEMENT);
    Button stoneButton(sf::Vector2f(BUTTON_SIZE_SMALL, BUTTON_SIZE_SMALL),   GRAY_COLOR,        sf::Vector2f(WINDOW_WIDTH - 50, 150),   "Stone", font, TEXT_SIZE_SMALL, BLACK_COLOR,  ButtonCategory::ELEMENT);
    Button acidButton(sf::Vector2f(BUTTON_SIZE_SMALL, BUTTON_SIZE_SMALL),    GREEN_COLOR,       sf::Vector2f(WINDOW_WIDTH - 50, 200),   "Acid", font, TEXT_SIZE_SMALL, BLACK_COLOR,   ButtonCategory::ELEMENT);
    Button smokeButton(sf::Vector2f(BUTTON_SIZE_SMALL, BUTTON_SIZE_SMALL),   DARK_GRAY_COLOR,   sf::Vector2f(WINDOW_WIDTH - 50, 250),   "Smoke", font, TEXT_SIZE_SMALL, WHITE_COLOR,  ButtonCategory::ELEMENT);
    Button largeButton(sf::Vector2f(BUTTON_SIZE_SMALL, BUTTON_SIZE_SMALL),   WHITE_COLOR,       sf::Vector2f(WINDOW_WIDTH - 100, 50),   "Large", font, TEXT_SIZE_SMALL, BLACK_COLOR,  ButtonCategory::SIZE);
    Button mediumButton(sf::Vector2f(BUTTON_SIZE_SMALL, BUTTON_SIZE_SMALL),  WHITE_COLOR,       sf::Vector2f(WINDOW_WIDTH - 100, 100),  "Medium", font, TEXT_SIZE_SMALL, BLACK_COLOR, ButtonCategory::SIZE);
    Button smallButton(sf::Vector2f(BUTTON_SIZE_SMALL, BUTTON_SIZE_SMALL),   WHITE_COLOR,       sf::Vector2f(WINDOW_WIDTH - 100, 150),  "Small", font, TEXT_SIZE_SMALL, BLACK_COLOR,  ButtonCategory::SIZE);
    Button oneButton(sf::Vector2f(BUTTON_SIZE_SMALL, BUTTON_SIZE_SMALL),     WHITE_COLOR,       sf::Vector2f(WINDOW_WIDTH - 150, 50),   "1", font, TEXT_SIZE_SMALL, BLACK_COLOR,      ButtonCategory::DENSITY);
    Button twoButton(sf::Vector2f(BUTTON_SIZE_SMALL, BUTTON_SIZE_SMALL),     WHITE_COLOR,       sf::Vector2f(WINDOW_WIDTH - 150, 100),  "2", font, TEXT_SIZE_SMALL, BLACK_COLOR,      ButtonCategory::DENSITY);
    Button threeButton(sf::Vector2f(BUTTON_SIZE_SMALL, BUTTON_SIZE_SMALL),   WHITE_COLOR,       sf::Vector2f(WINDOW_WIDTH - 150, 150),  "3", font, TEXT_SIZE_SMALL, BLACK_COLOR,      ButtonCategory::DENSITY);
    Button destroyButton(sf::Vector2f(BUTTON_SIZE_SMALL, BUTTON_SIZE_SMALL), WHITE_COLOR,       sf::Vector2f(WINDOW_WIDTH - 200, 50),   "Delete", font, TEXT_SIZE_SMALL, BLACK_COLOR, ButtonCategory::ELEMENT);
    Button resetButton(sf::Vector2f(BUTTON_SIZE_SMALL, BUTTON_SIZE_SMALL),   WHITE_COLOR,       sf::Vector2f(WINDOW_WIDTH - 200, 100),  "Reset", font, TEXT_SIZE_SMALL, BLACK_COLOR,  ButtonCategory::NONE);

    // Button Set Vector
    std::vector<ButtonSet> buttonSet = {
        // Button            Normal Color          Hover Color           Category                   Action
        { &sandButton,      YELLOW_COLOR,       DARK_YELLOW_COLOR, ButtonCategory::ELEMENT, ButtonAction::DRAW_SAND,     },
        { &waterButton,     BLUE_COLOR,         DARK_BLUE_COLOR,   ButtonCategory::ELEMENT, ButtonAction::DRAW_WATER,    },
        { &stoneButton,     GRAY_COLOR,         DARK_GRAY_COLOR,   ButtonCategory::ELEMENT, ButtonAction::DRAW_STONE,    },
        { &acidButton,      GREEN_COLOR,        DARK_GREEN_COLOR,  ButtonCategory::ELEMENT, ButtonAction::DRAW_ACID,     },
        { &smokeButton,     DARK_GRAY_COLOR,    BLACK_COLOR,       ButtonCategory::ELEMENT, ButtonAction::DRAW_SMOKE,    },
        { &largeButton,     WHITE_COLOR,        GRAY_COLOR,        ButtonCategory::SIZE,    ButtonAction::SET_LARGE,     },
        { &mediumButton,    WHITE_COLOR,        GRAY_COLOR,        ButtonCategory::SIZE,    ButtonAction::SET_MEDIUM,    },
        { &smallButton,     WHITE_COLOR,        GRAY_COLOR,        ButtonCategory::SIZE,    ButtonAction::SET_SMALL,     },
        { &oneButton,       WHITE_COLOR,        GRAY_COLOR,        ButtonCategory::DENSITY, ButtonAction::DENSITY_ONE,   },
        { &twoButton,       WHITE_COLOR,        GRAY_COLOR,        ButtonCategory::DENSITY, ButtonAction::DENSITY_TWO,   },
        { &threeButton,     WHITE_COLOR,        GRAY_COLOR,        ButtonCategory::DENSITY, ButtonAction::DENSITY_THREE, },
        { &destroyButton,   WHITE_COLOR,        GRAY_COLOR,        ButtonCategory::ELEMENT, ButtonAction::DESTROY,       },
        { &resetButton,     WHITE_COLOR,        GRAY_COLOR,        ButtonCategory::NONE,    ButtonAction::RESET_GRID,       },

    };

    sandButton.setOutline(OUTLINE_COLOR, OUTLINE_THICKNESS);
    largeButton.setOutline(OUTLINE_COLOR, OUTLINE_THICKNESS);
    twoButton.setOutline(OUTLINE_COLOR, OUTLINE_THICKNESS);

    while (window.isOpen()) {

        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed) {
                window.close();
            } else if (event.type == sf::Event::MouseButtonPressed) {
                // Button Functionality
                pixelPos = sf::Mouse::getPosition(window);
                worldPos = window.mapPixelToCoords(pixelPos);

                for (auto& b : buttonSet) {
                    if (b.button->isHovered(worldPos)) {
                        handleButtonClick(buttonSet, b, grid, drawIndicator);
                        break;
                    }
                }
            }
        }

        window.clear();

        // Mouse Coordinates
        pixelPos = sf::Mouse::getPosition(window);
        worldPos = window.mapPixelToCoords(pixelPos);

        int cellXPos = static_cast<int>(std::round(worldPos.x / 2));
        int cellYPos = static_cast<int>(std::round(worldPos.y / 2));

        drawIndicator.setPosition(worldPos.x, worldPos.y);

        // Button Hovering
        buttonHovered = false;
        for (auto& b : buttonSet) {
            if (b.button->isHovered(worldPos)) {
                b.button->getShape().setFillColor(b.hoverColor);
                buttonHovered = true;
            } else {
                b.button->getShape().setFillColor(b.normalColor);
            }
        }
        
        // Mouse
        if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
            if (!cursorHidden && !buttonHovered) { window.setMouseCursorVisible(false); drawIndicator.setOutlineThickness(OUTLINE_THICKNESS); cursorHidden = true; }
            if (cellXPos - DRAW_MULTIPLIER > 0 && cellXPos + DRAW_MULTIPLIER < CELLS_WIDTH && cellYPos - DRAW_MULTIPLIER > 0 && cellYPos + DRAW_MULTIPLIER < CELLS_HEIGHT) {
                for (int x = cellXPos - DRAW_MULTIPLIER; x < cellXPos + DRAW_MULTIPLIER; x++) {
                    for (int y = cellYPos - DRAW_MULTIPLIER; y < cellYPos + DRAW_MULTIPLIER; y++) {
                        int randN; if (DRAW_RANDOMNESS == 1) { randN = 1; } else { randN = rand() % DRAW_RANDOMNESS; }
                        if (randN == 1 && buttonHovered == false) {
                            grid.getCell(x, y).state = drawState;
                        }
                    }
                }
            }
        } else {
            if (cursorHidden) { window.setMouseCursorVisible(true); drawIndicator.setOutlineThickness(0); cursorHidden = false; }
        }


        // Physics: Liquids/Solids
        for (int y = CELLS_HEIGHT - 1; y >= 0; y--) {
            bool leftToRight = (rand() % 2 == 0);
            if (leftToRight) {
                for (int x = 0; x < CELLS_WIDTH; x++) {
                    switch (grid.getCell(x, y).state) {
                        case CState::NONE: { break; }
                        case CState::SAND: { sand.updateMovableSolid(grid, x, y); break; }
                        case CState::STONE: { stone.updateImmovableSolid(grid, x, y); break; }
                        case CState::WATER: { water.updateLiquid(grid, x, y); break; }
                        case CState::ACID: { acid.updateLiquid(grid, x, y); break; }
                        default: break;
                    }
                }
            } else {
                for (int x = CELLS_WIDTH - 1; x > 0; x--) {
                    switch (grid.getCell(x, y).state) {
                        case CState::NONE: { break; }
                        case CState::SAND: { sand.updateMovableSolid(grid, x, y); break; }
                        case CState::STONE: { stone.updateImmovableSolid(grid, x, y); break; }
                        case CState::WATER: { water.updateLiquid(grid, x, y); break; }
                        case CState::ACID: { acid.updateLiquid(grid, x, y); break; }
                        default: break;
                    }
                }   
            }
        }

        // Physics: Gases
        for (int y = 0; y < CELLS_HEIGHT; y++) {
            bool leftToRight = (rand() % 2 == 0);
            if (leftToRight) {
                for (int x = 0; x < CELLS_WIDTH; x++) {
                    switch (grid.getCell(x, y).state) {
                        case CState::SMOKE: { smoke.updateGas(grid, x, y); break; }
                        default: break;
                    }
                }
            } else {
                for (int x = CELLS_WIDTH - 1; x > 0; x--) {
                    switch (grid.getCell(x, y).state) {
                        case CState::SMOKE: { smoke.updateGas(grid, x, y); break; }
                        default: break;
                    }
                }   
            }
        }

        // Draw
        for (int y = 0; y < CELLS_HEIGHT; y++) {
            for (int x = 0; x < CELLS_WIDTH; x++) {
                sf::Color color = getColor(grid.getCell(x, y).state, grid.getCell(x, y).color);
                image.setPixel(x, y, color);
            }
        }

        texture.loadFromImage(image);
        sprite.setTexture(texture);
        sprite.setScale(2, 2);

        window.draw(sprite);

        window.draw(drawIndicator);

        sandButton.draw(window);
        waterButton.draw(window);
        stoneButton.draw(window);
        acidButton.draw(window);
        smokeButton.draw(window);

        largeButton.draw(window);
        mediumButton.draw(window);
        smallButton.draw(window);

        oneButton.draw(window);
        twoButton.draw(window);
        threeButton.draw(window);

        destroyButton.draw(window);
        resetButton.draw(window);

        window.display();
    }
    
}

sf::Color Game::getColor(CState state, int integer) {
    switch (state) {
        case CState::NONE:  { return BACKGROUND_COLOR; break; }
        case CState::SAND:  { return SAND_COLORS[integer]; break; }
        case CState::WATER: { return WATER_COLORS[integer]; break; }
        case CState::ACID:  { return ACID_COLORS[integer]; break; }
        case CState::STONE: { return STONE_COLORS[integer]; break; }
        case CState::SMOKE: { return SMOKE_COLORS[integer]; break; }
        default: break;
    }
    return BLACK_COLOR;
}

void Game::handleOutlines(std::vector<ButtonSet>& buttons, Button& currButton) {
    for (auto& b : buttons) {
        if (b.button->getCategory() == currButton.getCategory()) {
            b.button->setOutline(WHITE_COLOR, 0);
        }
    }
}

void Game::handleButtonClick(std::vector<ButtonSet>& buttonSet, ButtonSet& b, Grid& grid, sf::RectangleShape& drawIndicator) {
    handleOutlines(buttonSet, *b.button);
    if (b.button->getCategory() != ButtonCategory::NONE) { b.button->setOutline(OUTLINE_COLOR, OUTLINE_THICKNESS); }

    switch (b.action) {
        case ButtonAction::DRAW_SAND: { drawState = CState::SAND; break; }
        case ButtonAction::DRAW_WATER: { drawState = CState::WATER; break;}
        case ButtonAction::DRAW_STONE: { drawState = CState::STONE; break;}
        case ButtonAction::DRAW_ACID: { drawState = CState::ACID; break;}
        case ButtonAction::DRAW_SMOKE: { drawState = CState::SMOKE; break;}
        case ButtonAction::SET_LARGE: { DRAW_MULTIPLIER = 10; handleDrawIndicator(drawIndicator); break;}
        case ButtonAction::SET_MEDIUM: { DRAW_MULTIPLIER = 5; handleDrawIndicator(drawIndicator); break;}
        case ButtonAction::SET_SMALL: { DRAW_MULTIPLIER = 1; handleDrawIndicator(drawIndicator); break;}
        case ButtonAction::DENSITY_ONE: { DRAW_RANDOMNESS = 1; break;}
        case ButtonAction::DENSITY_TWO: { DRAW_RANDOMNESS = 5; break;}
        case ButtonAction::DENSITY_THREE: { DRAW_RANDOMNESS = 15; break;}
        case ButtonAction::DESTROY: { drawState = CState::NONE; break;}
        case ButtonAction::RESET_GRID: { grid.resetCells(CELLS_WIDTH, CELLS_HEIGHT); break;}
        default: break;

    }
}

void Game::handleDrawIndicator(sf::RectangleShape& drawIndicator) {
    drawIndicator.setSize(sf::Vector2f(DRAW_MULTIPLIER * 4, DRAW_MULTIPLIER * 4));
    drawIndicator.setOrigin(drawIndicator.getSize().x / 2, drawIndicator.getSize().y / 2);
}