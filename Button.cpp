#include "Button.h"
//so self explanatory and nice
Button::Button(sf::Vector2f _position, std::function<void(void)> _onClick) {
    position = _position;
    callback = _onClick;

}
void Button::setSprite(sf::Sprite *_sprite) {
    sprite = _sprite;
}
sf::Sprite* Button::getSprite() {
    return sprite;
}
sf::Vector2f Button::getPosition() {
    return position;
}
void Button::onClick() {
    callback();
}
bool Button::checkIfClicked(sf::Vector2i mousePosition) {
    sf::FloatRect buttonBounds = sprite->getGlobalBounds();
    if (buttonBounds.contains(mousePosition.x, mousePosition.y)) {
        return true;
    }
    return false;
}
