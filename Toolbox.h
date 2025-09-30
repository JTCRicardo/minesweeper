#pragma once
#include <SFML/Graphics.hpp>
#include "GameState.h"
#include "Button.h"
#include "Tile.h"
class Toolbox {
public:
    //when they go private i go publicer
    //everything is public in toolbox (i know its bad practice but i deserve it after dealing with the rest of this nonsense)
    sf::RenderWindow window;
    GameState* gameState;
    Button* debugButton;
    Button* newGameButton;
    Button* testButton1;
    Button* testButton2;
    static Toolbox& getInstance();
    static int debugCounter;
    void gameLoop();
    bool mainButtonCheckers(sf::Vector2i mousePosition);
    void tileButtonCheckers(sf::Vector2i mousePosition, bool leftOrRight);
    vector<vector<Tile*>>* boardptr;
    bool test1active;
    bool test2active;
    void deleteGameState(GameState* game);
    void deleteTile(Tile* tile);
    void counter();
    bool checkWin();
    sf::Sprite* debugSprite;
    sf::Sprite* newGameSprite;
    sf::Sprite* test1Sprite;
    sf::Sprite* test2Sprite;
    sf::Texture reset;
    sf::Texture test1;
    sf::Texture test2;
    sf::Texture debug;
    sf::Texture counterTexture;
    sf::Sprite* digit1Sprite;
    sf::Sprite* digit2Sprite;
    sf::Sprite* digit3Sprite;
    int mineCount;

private:
    Toolbox();
    static Toolbox* instance;
};
