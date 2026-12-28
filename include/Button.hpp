#pragma once

#include "Constants.hpp"
#include "SFML/Graphics.hpp"

enum ButtonAction {
    DRAW_SAND,
    DRAW_WATER,
    DRAW_STONE,
    DRAW_ACID,
    DRAW_SMOKE,
    SET_LARGE,
    SET_MEDIUM,
    SET_SMALL,
    DENSITY_ONE,
    DENSITY_TWO,
    DENSITY_THREE,
    RESET_GRID,
    DESTROY,
};

enum ButtonCategory {
    ELEMENT,
    SIZE,
    DENSITY, 
    NONE,
};

struct ButtonSet {
    Button* button;
    const sf::Color& normalColor;
    const sf::Color& hoverColor;
    ButtonCategory category;
    ButtonAction action;
};

class Button {
    public:
        Button(const sf::Vector2f shapeSize, const sf::Color& shapeColor, const sf::Vector2f position, const std::string& text, const sf::Font& font, const int& charSize, const sf::Color& textColor, const ButtonCategory& bCategory);

        sf::Text& getLabel();
        sf::RectangleShape& getShape();
        ButtonCategory getCategory();

        void setOutline(const sf::Color& color, const int& thickness);
        void draw(sf::RenderWindow& window);
        bool isHovered(const sf::Vector2f& mousePos) const;
        
    private:
        sf::Text label;
        sf::RectangleShape shape;
        ButtonCategory category;
        void centerLabel();
};