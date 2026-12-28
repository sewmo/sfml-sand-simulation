#pragma once

#include <SFML/Graphics.hpp>
#include <string>

class Button;

// ###################### Structs ###########################



// ###################### Paths #############################

inline const std::string FONTS_PATH = "assets/fonts/";
inline const std::string IMAGES_PATH = "assets/images/";
inline const std::string SOUNDS_PATH = "assets/sounds/";

// ###################### Window ############################

constexpr int WINDOW_WIDTH = 800;
constexpr int WINDOW_HEIGHT = 800;
inline const std::string WINDOW_NAME = "Simulation";

// ###################### Game Display ######################

constexpr int CELLS_WIDTH = WINDOW_WIDTH / 2;
constexpr int CELLS_HEIGHT = WINDOW_HEIGHT / 2; 

// ###################### Sizes #############################

constexpr int TEXT_SIZE_SMALL = 10;
constexpr int TEXT_SIZE_MEDIUM = 16;
constexpr int TEXT_SIZE_LARGE = 24;

constexpr int BUTTON_SIZE_SMALL = 35;
constexpr int BUTTON_SIZE_MEDIUM = 60;
constexpr int BUTTON_SIZE_LARGE = 100;

constexpr int OUTLINE_THICKNESS = 2;

// ###################### Colors ############################

inline const sf::Color RED_COLOR = sf::Color(255, 0, 0, 255);
inline const sf::Color BLUE_COLOR = sf::Color(0, 0, 255, 255);
inline const sf::Color YELLOW_COLOR = sf::Color(255, 255, 0, 255);
inline const sf::Color GREEN_COLOR = sf::Color(0, 255, 0, 255);
inline const sf::Color WHITE_COLOR = sf::Color(255, 255, 255, 255);
inline const sf::Color BLACK_COLOR = sf::Color(0, 0, 0, 255);
inline const sf::Color GRAY_COLOR = sf::Color(128, 128, 128, 255);

inline const sf::Color DARK_RED_COLOR = sf::Color(128, 0, 0, 255);
inline const sf::Color DARK_BLUE_COLOR = sf::Color(0, 0, 155, 255);
inline const sf::Color DARK_YELLOW_COLOR = sf::Color(155, 155, 0, 255);
inline const sf::Color DARK_GREEN_COLOR = sf::Color(0, 155, 0, 255);
inline const sf::Color DARK_GRAY_COLOR = sf::Color(50, 50, 50, 255);
inline const sf::Color BACKGROUND_COLOR = sf::Color(15, 15, 15, 255);

static const sf::Color SAND_COLORS[3] =  {sf::Color(225, 225, 0, 255), sf::Color(195, 195, 0, 255), sf::Color(180, 180, 0, 255)};
static const sf::Color WATER_COLORS[3] = {sf::Color(0, 0, 250, 255), sf::Color(0, 0, 250, 255), sf::Color(0, 0, 250, 255)};
static const sf::Color ACID_COLORS[3] =  {sf::Color(0, 240, 0, 255), sf::Color(0, 240, 0, 255), sf::Color(0, 240, 0, 255)};
static const sf::Color STONE_COLORS[3] = {sf::Color(130, 130, 130, 255), sf::Color(100, 100, 100, 255), sf::Color(70, 70, 70, 255)};
static const sf::Color SMOKE_COLORS[3] = {sf::Color(80, 80, 80, 100), sf::Color(50, 50, 50, 100), sf::Color(30, 30, 30, 100)};

inline const sf::Color OUTLINE_COLOR = RED_COLOR;

// ###################### Gameplay ############################



