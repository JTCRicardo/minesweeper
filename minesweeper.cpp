#include <iostream>
#include "minesweeper.h"
#include "Toolbox.h"
#include "GameState.h"
#include "Tile.h"
//this entire project was kind of a pain to write. im not gonna comment too much cause its annoying
int main()
{
    return launch();
}
int launch() {
    //also quick notes. my flags are invisible during debugmode but they are still there
    //saw tony do it
    //also my file paths do not say p4-data
    Toolbox& toolbox = Toolbox::getInstance();
    //very important not to call Toolbox::getInstance() in anything that gets called in the toolbox constructor
    for (int i = 0; i < (*Toolbox::getInstance().boardptr).size(); i++) {
        for (int j = 0; j < (*Toolbox::getInstance().boardptr)[i].size(); j++) {
            std::array<Tile*, 8> arr = {nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr};
            (*Toolbox::getInstance().boardptr)[i][j]->setNeighbors(arr);
        }
    }
    toolbox.gameLoop();
    return 0;
}
void restart() {
    //there's a lot of checks to see what happens here. that's the theme of this project
    //because the requirements made it weird to write
    if (getDebugMode()) {
        toggleDebugMode();
    }
    Tile::tileCount = 0;
    Toolbox::getInstance().deleteGameState(Toolbox::getInstance().gameState);
    if (Toolbox::getInstance().test1active) {
        Toolbox::getInstance().gameState = new GameState("boards/testboard1.brd");
        Toolbox::getInstance().test1active = false;
        Toolbox::getInstance().boardptr = &(Toolbox::getInstance().gameState)->board;
        Toolbox::getInstance().mineCount = Toolbox::getInstance().gameState->getMineCount();
    } else if (Toolbox::getInstance().test2active) {
        Toolbox::getInstance().gameState = new GameState("boards/testboard2.brd");
        Toolbox::getInstance().test2active = false;
        Toolbox::getInstance().boardptr = &(Toolbox::getInstance().gameState)->board;
        Toolbox::getInstance().mineCount = Toolbox::getInstance().gameState->getMineCount();
    }else {
        Toolbox::getInstance().gameState = new GameState();
        Toolbox::getInstance().boardptr = &(Toolbox::getInstance().gameState)->board;
        Toolbox::getInstance().mineCount = Toolbox::getInstance().gameState->getMineCount();
    }
    for (int i = 0; i < (*Toolbox::getInstance().boardptr).size(); i++) {
        for (int j = 0; j < (*Toolbox::getInstance().boardptr)[i].size(); j++) {
            std::array<Tile*, 8> arr = {nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr};
            (*Toolbox::getInstance().boardptr)[i][j]->setNeighbors(arr);
        }
    }
}
void toggleDebugMode() {
    //because it was more convenient to just write the functionality in render
    Toolbox::debugCounter++;
}

bool getDebugMode() {
    if (Toolbox::debugCounter % 2 == 0) {
        return false;
    } else {
        return true;
    }
}
void render() {
    //renders everything every frame
    Toolbox& renderBox = Toolbox::getInstance();
    for(vector<Tile*> rows : *renderBox.boardptr) {
        for (Tile* tile: rows) {
            tile->draw();
        }
    }

    renderBox.window.draw(*renderBox.debugButton->getSprite());
    renderBox.window.draw(*renderBox.testButton1->getSprite());
    renderBox.window.draw(*renderBox.testButton2->getSprite());
    renderBox.window.draw(*renderBox.newGameButton->getSprite());
    if (getDebugMode()) {
        sf::Texture mineTexture;
        mineTexture.loadFromFile("images/mine.png");
        sf::Sprite mineSprite;
        mineSprite.setTexture(mineTexture);
        //started using auto more when i got lazy of typing
        for(const auto& rows : *Toolbox::getInstance().boardptr) {
            for (Tile* tile: rows) {
                if (tile->hasMine) {
                    mineSprite.setPosition(tile->getLocation());
                    Toolbox::getInstance().window.draw(mineSprite);
                }
            }
        }
    }
    renderBox.counter();
    if (renderBox.gameState->getPlayStatus() == GameState::WIN) {
        sf::Texture winTexture;
        winTexture.loadFromFile("images/face_win.png");
        sf::Sprite winSprite;
        winSprite.setTexture(winTexture);
        winSprite.setPosition(sf::Vector2f(300, 512));
        renderBox.window.draw(winSprite);
    }
    if (renderBox.gameState->getPlayStatus() == GameState::LOSS) {
        sf::Texture loseTexture;
        loseTexture.loadFromFile("images/face_lose.png");
        sf::Sprite loseSprite;
        loseSprite.setTexture(loseTexture);
        loseSprite.setPosition(sf::Vector2f(300, 512));
        renderBox.window.draw(loseSprite);
    }
}