#include "Tile.h"
#include "Toolbox.h"
#include "GameState.h"
#include <iostream>
int Tile::tileCount = 0;
//static variable to get which tile is actually be used
Tile::Tile(sf::Vector2f position) {
    _position = position;
    thisTileCount = tileCount;
    tileCount++;
    setState(HIDDEN);
    //i guess it would be more efficient to initaliaze all textures once in the toolbox
    //but i didnt want to rewrite
    hiddenTile.loadFromFile("images/tile_hidden.png");
    revealedTile.loadFromFile("images/tile_revealed.png");
    mine.loadFromFile("images/mine.png");
    flag.loadFromFile("images/flag.png");
    one.loadFromFile("images/number_1.png");
    two.loadFromFile("images/number_2.png");
    three.loadFromFile("images/number_3.png");
    four.loadFromFile("images/number_4.png");
    five.loadFromFile("images/number_5.png");
    six.loadFromFile("images/number_6.png");
    seven.loadFromFile("images/number_7.png");
    eight.loadFromFile("images/number_8.png");
    lose.loadFromFile("images/face_lose.png");
    sprite = new sf::Sprite();
    layeredSprite = new sf::Sprite();
}
sf::Vector2f Tile::getLocation() {
    return _position;
}
void Tile::setState(State _state) {
    state = _state;
}

Tile::State Tile::getState() {
    return state;
}
void Tile::getBoard(GameState* _state) {
    //weird function but i needed this data kinda
    boardptr = &_state->board;
    if (_state->dimensions.x == -1 and _state->dimensions.y == -1) {
        width = _state->board[0].size();
        height = _state->board.size();

    } else {
        width = _state->dimensions.x;
        height = _state->dimensions.y;
    }
    //the dimensions.x and dimensions.y they give you here do not correspond to rows and columns
    if (_state->numBoard[thisTileCount/width][thisTileCount%width] == 1) {
        hasMine = true;
    } else {
        hasMine = false;
    }
}
void Tile::setNeighbors(std::array<Tile*, 8> _neighbors) {
    //i hated this function
    getBoard(Toolbox::getInstance().gameState);
    int x = thisTileCount / width;
    int y = thisTileCount % width;
    neighbors = _neighbors;
    int count = 0;
    //this just iterates left to right down to up over every neighbor
    //loop is a little weird but its fine
    for (int xpos = -1; xpos <= 1; xpos++) {
        for (int ypos = -1; ypos <= 1; ypos++) {
            if (xpos == 0 && ypos == 0) {
                continue;
            }
            int neighborX = x + xpos;
            int neighborY = y + ypos;
            if (neighborX >= 0 and neighborX < height and neighborY >= 0 and neighborY < width) {
                neighbors[count] = (*boardptr)[neighborX][neighborY];
            } else {
                neighbors[count] = nullptr;
            }
            count++;
        }
    }
}

std::array<Tile*, 8>& Tile::getNeighbors() {
    return neighbors;
}
void Tile::onClickLeft() {
    if (!(state == FLAGGED or state == REVEALED)) {
        if (hasMine == false) {
            int count = 0;
            setState(State::REVEALED);
            for (int i = 0; i < 8; i++) {
                if (neighbors[i] != nullptr) {
                    if (neighbors[i]->hasMine) {
                        count++;
                    }
                }
            }
            finalCount = count;
            if (count == 0) {
                revealNeighbors();
            }
        } else {
            setState(EXPLODED);
            endGame();
        }
    }
}
void Tile::onClickRight() {
    if (state == FLAGGED) {
        state = HIDDEN;
    } else if (state == HIDDEN) {
        state = FLAGGED;
    }
}
void Tile::draw() {
    //draw everything
    //i never want to look at this function again. but it was easy to write
    Toolbox& toolbox = Toolbox::getInstance();
    sf::RenderWindow& window = toolbox.window;
    //potential memory issues
    if (state == HIDDEN or state == FLAGGED)  {
        sprite->setTexture(hiddenTile);
        sprite->setPosition(_position);
        toolbox.window.draw(*sprite);
        if (state == FLAGGED and Toolbox::debugCounter % 2 == 0) {
            layeredSprite->setTexture(flag);
            layeredSprite->setPosition(_position);
            toolbox.window.draw(*layeredSprite);
        }
    }
    if (state == REVEALED or state == EXPLODED) {
        sprite->setTexture(revealedTile);
        sprite->setPosition(_position);
        toolbox.window.draw(*sprite);
        if (state == EXPLODED) {
            layeredSprite->setTexture(mine);
            layeredSprite->setPosition(_position);
            toolbox.window.draw(*layeredSprite);
        } else {
            if (finalCount != 0) {
                //i apologize for this disgusting code thats about to come up but i couldnt think
                //of anything else. this project is so long. im just trying to keep things simple
                //so i dont lose my mind debugging
                if (finalCount == 1) {
                    layeredSprite->setTexture(one);
                    layeredSprite->setPosition(_position);
                    toolbox.window.draw(*layeredSprite);
                } else if (finalCount == 2) {
                    layeredSprite->setTexture(two);
                    layeredSprite->setPosition(_position);
                    toolbox.window.draw(*layeredSprite);
                } else if (finalCount == 3) {
                    layeredSprite->setTexture(three);
                    layeredSprite->setPosition(_position);
                    toolbox.window.draw(*layeredSprite);
                } else if (finalCount == 4) {
                    layeredSprite->setTexture(four);
                    layeredSprite->setPosition(_position);
                    toolbox.window.draw(*layeredSprite);
                } else if (finalCount == 5) {
                    layeredSprite->setTexture(five);
                    layeredSprite->setPosition(_position);
                    toolbox.window.draw(*layeredSprite);
                } else if (finalCount == 6) {
                    layeredSprite->setTexture(six);
                    layeredSprite->setPosition(_position);
                    toolbox.window.draw(*layeredSprite);
                } else if (finalCount == 7) {
                    layeredSprite->setTexture(seven);
                    layeredSprite->setPosition(_position);
                    toolbox.window.draw(*layeredSprite);
                } else if (finalCount == 8) {
                    layeredSprite->setTexture(eight);
                    layeredSprite->setPosition(_position);
                    toolbox.window.draw(*layeredSprite);
                }
            }
        }
    }
}
void Tile::revealNeighbors() {
    //for the longest time i didnt realize that i was having an issue with recursively calling this function
    //on already revealed tiles. the != revealed is important
    //also make sure not to access nullptrs i did that so much and had so many errors
    for (int i = 0; i < 8; i++) {
        int count = 0;
        if (neighbors[i] != nullptr and neighbors[i]->getState() != REVEALED) {
            for (int j = 0; j < 8; j++) {
                if (neighbors[i]->neighbors[j] != nullptr) {
                    if (neighbors[i]->neighbors[j]->hasMine) {
                        count++;
                    }
                }
            }
            neighbors[i]->finalCount = count;
            neighbors[i]->setState(REVEALED);
            if (count == 0)
                neighbors[i]->revealNeighbors();
        }
    }
}
void Tile::endGame() {
    for (auto row : *boardptr) {
        for (auto col : row) {
            if (col->hasMine) {
                col->setState(EXPLODED);
            }
        }
    }
    Toolbox::getInstance().gameState->setPlayStatus(GameState::LOSS);
}
bool Tile::checkIfClicked(sf::Vector2i mousePosition) {
    sf::FloatRect buttonBounds = sprite->getGlobalBounds();
    if (buttonBounds.contains(mousePosition.x, mousePosition.y)) {
        return true;
    }
    return false;
}
