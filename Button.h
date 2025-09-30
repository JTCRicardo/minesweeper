#pragma once
#include <SFML/Graphics.hpp>
//my favorite class. the one i had the least trouble with. havent touched this in a while
class Button {
public:
    //idk why the constructor is written by that but you're gonna have to use a lambda to call a function
    //silly
    Button(sf::Vector2f _positon, std::function<void(void)> _onClick);
    sf::Vector2f getPosition();
    sf::Sprite* getSprite();
    void setSprite(sf::Sprite* _sprite);
    void onClick();
private:
    sf::Vector2f position;
    sf::Sprite* sprite;
    std::function<void(void)> callback;
    bool checkIfClicked(sf::Vector2i mousePosition);
    friend class Toolbox;

};