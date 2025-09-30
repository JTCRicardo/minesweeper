#pragma once
#include <SFML/Graphics.hpp>
//#include "Tile.h"
#include <vector>
#include <fstream>
#include <string>
class Tile;
//trying to remove circular dependency
//was difficult
using std::string;
using std::vector;
class GameState {
public:
    enum PlayStatus {WIN, LOSS, PLAYING};
    GameState(sf::Vector2i _dimensions = sf::Vector2i(25, 16), int _numberOfMines = 50);
    GameState(const char* filepath);
    int getFlagCount();
    int getMineCount();
    Tile* getTile(int x, int y);
    PlayStatus getPlayStatus();
    void setPlayStatus(PlayStatus _status);
private:
    ~GameState();
    PlayStatus status;
    sf::Vector2i dimensions;
    int numberOfMines;
    vector<vector<int>> numBoard;
    vector<vector<Tile*>> board;
    friend class Tile;
    friend class Toolbox;
    friend void deleteGameState(GameState* game);
    friend void restart();
};