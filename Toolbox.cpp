#include "Toolbox.h"
#include "minesweeper.h"
#include <cmath>
int Toolbox::debugCounter = 0;
Toolbox::Toolbox() {
    window.create(sf::VideoMode(800, 600),"P4-Minesweeper, Ricardo Santos");
    //initalize everything but be careful not to call getinstance in anything initalized here.
    //delete gamestate on restart that should be all thats necessary
    sf::Vector2f debugPosition = sf::Vector2f(520.0,512.0);
    sf::Vector2f newGamePosition = sf::Vector2f(300.0,512.0);
    sf::Vector2f test1Position = sf::Vector2f(585.0,512.0);
    sf::Vector2f test2Position = sf::Vector2f(650.0,512.0);
    test1active = false;
    test2active = false;
    debugButton = new Button(debugPosition, std::function<void()>([&](){toggleDebugMode();}));
    newGameButton = new Button(newGamePosition, std::function<void()>([&](){restart();}));
    testButton1 = new Button(test1Position, std::function<void()>([&](){restart();}));
    testButton2 = new Button(test2Position, std::function<void()>([&](){restart();}));
    reset.loadFromFile("images/face_happy.png");
    debug.loadFromFile("images/debug.png");
    test1.loadFromFile("images/test_1.png");
    test2.loadFromFile("images/test_2.png");
    counterTexture.loadFromFile("images/digits.png");
    digit1Sprite = new sf::Sprite();
    digit2Sprite = new sf::Sprite();
    digit3Sprite = new sf::Sprite();
    debugSprite = new sf::Sprite();
    debugSprite->setTexture(debug);
    debugSprite->setPosition(debugButton->getPosition());
    newGameSprite = new sf::Sprite();
    newGameSprite->setTexture(reset);
    newGameSprite->setPosition(newGameButton->getPosition());
    test1Sprite = new sf::Sprite();
    test1Sprite->setTexture(test1);
    test1Sprite->setPosition(testButton1->getPosition());
    test2Sprite = new sf::Sprite();
    test2Sprite->setTexture(test2);
    test2Sprite->setPosition(testButton2->getPosition());
    debugButton->setSprite(debugSprite);
    newGameButton->setSprite(newGameSprite);
    testButton1->setSprite(test1Sprite);
    testButton2->setSprite(test2Sprite);
    gameState = new GameState();
    boardptr = &gameState->board;
    mineCount = gameState->getMineCount();
}
Toolbox& Toolbox::getInstance() {
    static Toolbox instance;
    return instance;
}
void Toolbox::gameLoop() {
    //fun/unfun gameloop
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            if (gameState->status == GameState::PLAYING) {
                if (event.type == sf::Event::MouseButtonPressed) {
                    if (event.mouseButton.button == sf::Mouse::Left) {
                        sf::Vector2i mousePosition = sf::Mouse::getPosition(window);
                        if (mainButtonCheckers(mousePosition) == false) {
                            tileButtonCheckers(mousePosition, true);
                        }
                    } else if (event.mouseButton.button == sf::Mouse::Right) {
                        sf::Vector2i mousePosition = sf::Mouse::getPosition(window);
                        tileButtonCheckers(mousePosition, false);
                    }
                }
            }
            if (checkWin()) {
                gameState->setPlayStatus(GameState::WIN);
                debugCounter = 0;
            }
            if (gameState->status == GameState::WIN or gameState->status == GameState::LOSS) {
                if (event.type == sf::Event::MouseButtonPressed) {
                    if (event.mouseButton.button == sf::Mouse::Left) {
                        sf::Vector2i mousePosition = sf::Mouse::getPosition(window);
                        mainButtonCheckers(mousePosition);
                    }
                }
            }
        }
        window.clear(sf::Color::White);
        render();
        window.display();
    }
    //render();
}
bool Toolbox::mainButtonCheckers(sf::Vector2i mousePosition) {
    if (gameState->status == GameState::PLAYING) {
        if (debugButton->checkIfClicked(mousePosition)) {
            debugButton->onClick();
            return true;
        }
    }
    if (newGameButton->checkIfClicked(mousePosition)) {
        newGameButton->onClick();
        return true;
    }
    if (testButton1->checkIfClicked(mousePosition)) {
        test1active = true;
        testButton1->onClick();
        return true;
    }
    if (testButton2->checkIfClicked(mousePosition)) {
        test2active = true;
        testButton2->onClick();
        return true;
    }
    return false;
}
void Toolbox::tileButtonCheckers(sf::Vector2i mousePosition, bool leftOrRight) {
    for(vector<Tile*> rows : gameState->board) {
        for (Tile* tile: rows) {
            if (tile->checkIfClicked(mousePosition)) {
                if (leftOrRight) {
                    tile->onClickLeft();
                }
                else {
                    tile->onClickRight();
                }
            }
            //there should be no need to break here to save time cause the function is only ever
            //called with the correct click
            //very nested tho. i apologize (update: my code gets worse in other areas)
        }
    }
}
void Toolbox::deleteGameState(GameState* game) {
    delete game;
}
bool Toolbox::checkWin() {
    for (vector<Tile*> rows : gameState->board) {
        for (Tile* tile: rows) {
            if (tile->hasMine == false and (tile->getState() != Tile::REVEALED))
                return false;
        }
    }
    for (vector<Tile*> rows : gameState->board) {
        for (Tile* tile: rows) {
            if (tile->hasMine)
                tile->setState(Tile::FLAGGED);
        }
    }
    return true;
}
void Toolbox::counter() {
    int digit = mineCount - gameState->getFlagCount();
    digit1Sprite->setTexture(counterTexture);
    digit2Sprite->setTexture(counterTexture);
    digit3Sprite->setTexture(counterTexture);
    int hundreds;
    int tens;
    int ones;
    if (digit > 0) {
        hundreds = digit / 100;
        tens = (digit /10) % 10;
        ones = digit % 10;
    }
    else if (digit == 0) {
        hundreds = 0;
        tens = 0;
        ones = 0;
    }
    else if (digit < 0) {
        hundreds = 10;
        tens = (abs(digit) /10) % 10;
        ones = abs(digit) % 10;
    }
    //this is kinda like pointer arithmetic write
    //but with pixels lol
    digit1Sprite->setTextureRect(sf::IntRect(hundreds * 21, 0, 21, 32));
    digit2Sprite->setTextureRect(sf::IntRect(tens * 21, 0, 21, 32));
    digit3Sprite->setTextureRect(sf::IntRect(ones * 21, 0, 21, 32));
    digit1Sprite->setPosition(sf::Vector2f(0, 512));
    digit2Sprite->setPosition(sf::Vector2f(22, 512));
    digit3Sprite->setPosition(sf::Vector2f(44, 512));
    window.draw(*digit1Sprite);
    window.draw(*digit2Sprite);
    window.draw(*digit3Sprite);
}