#include "Button.hpp"

Button::Button(const sf::Vector2f shapeSize, const sf::Color& shapeColor, const sf::Vector2f position, const std::string& text, const sf::Font& font, const int& charSize, const sf::Color& textColor, const ButtonCategory& bCategory) {

    shape.setOrigin(shapeSize.x / 2.0f, shapeSize.y / 2.0f);

    shape.setSize(shapeSize);
    shape.setFillColor(shapeColor);
    shape.setPosition(position);
    label.setString(text);
    label.setFont(font);
    label.setCharacterSize(charSize);
    label.setFillColor(textColor);
    category = bCategory;


    centerLabel();
}

sf::Text& Button::getLabel() {
    return label;
}

sf::RectangleShape& Button::getShape() {
    return shape;
}

ButtonCategory Button::getCategory() {
    return category;
}

void Button::setOutline(const sf::Color& color, const int& thickness) {
    shape.setOutlineColor(color);
    shape.setOutlineThickness(thickness);
}

void Button::draw(sf::RenderWindow& window) {
    window.draw(shape);
    window.draw(label);
}

bool Button::isHovered(const sf::Vector2f& mousePos) const {
    return shape.getGlobalBounds().contains(mousePos);
}

void Button::centerLabel() {
    sf::FloatRect textRect = label.getLocalBounds();
    label.setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);

    label.setPosition(shape.getPosition().x, shape.getPosition().y);
}