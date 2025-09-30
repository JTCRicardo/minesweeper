#include "GameState.h"
#include <random>
#include "Tile.h"
#include "Toolbox.h"
std::mt19937 mt(time(0));
GameState::GameState(sf::Vector2i _dimensions, int _numberOfMines) {
    setPlayStatus(PLAYING);
    dimensions = _dimensions;
    numberOfMines = _numberOfMines;
    numBoard = vector<vector<int>>(dimensions.y, vector<int>(dimensions.x, 0));
    int minesCopy = numberOfMines;
    std::uniform_int_distribution<int> xgen(0, dimensions.x - 1);
    std::uniform_int_distribution<int> ygen(0, dimensions.y - 1);
    //rememeber. [x,y] is [rows, column] which is [height, width]
    //maybe this is too random. i dont usually get huge clumps in my board
    while (minesCopy > 0) {
        int ranx = xgen(mt);
        int rany = ygen(mt);
        if (numBoard[rany][ranx] == 0) {
            numBoard[rany][ranx] = 1;
            minesCopy--;
        }
    }
    board = vector<vector<Tile*>>(dimensions.y, vector<Tile*>(dimensions.x, nullptr));
    for (int i = 0; i < dimensions.y; i++) {
        for (int j = 0; j < dimensions.x; j++) {
            //ok because of the way x and y work i actually need to draw this differently
            //i mean i kinda forgot math here
            //but like if you think about it youll get it
            sf::Vector2f pos = sf::Vector2f(j * 32, i * 32);
            Tile* tile = new Tile(pos);
            tile->setState(Tile::HIDDEN);
            board[i][j] = tile;
        }
    }
}
GameState::GameState(const char *filepath) {
    setPlayStatus(PLAYING);
    dimensions = sf::Vector2i(-1, -1);
    std::ifstream file(filepath);
    vector<vector<char>> boardRows;
    string line;
    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }
        vector<char> eachLine(line.begin(), line.end());
        boardRows.push_back(eachLine);
    }
    file.close();
    for (auto row : boardRows) {
        vector<int> fileGame;
        for (auto col : row) {
            if (col == '0') {
                fileGame.push_back(0);
            }
            if (col == '1') {
                fileGame.push_back(1);
            }
        }
        numBoard.push_back(fileGame);
    }
    board = vector<vector<Tile*>>(numBoard.size(), vector<Tile*>(numBoard[0].size(), nullptr));
    for (int i = 0; i < numBoard.size(); i++) {
        for (int j = 0; j < numBoard[i].size(); j++) {
            sf::Vector2f pos = sf::Vector2f(j * 32, i * 32);
            //probably need to edit position
            Tile* tile = new Tile(pos);
            tile->setState(Tile::HIDDEN);
            board[i][j] = tile;
        }
    }
    //this is lowkey like my last function i created. and i kinda did a double iteration
    //when i didnt need to cause of the wait i wrote hasMine in tile.
    //but like it should be fine
}
//these next two functions are useful in counter()
int GameState::getFlagCount() {
    int flagCount = 0;
    for (int i = 0; i < board.size(); i++) {
        for (int j = 0; j < board[i].size(); j++) {
            if (board[i][j]->getState() == Tile::State::FLAGGED) {
                flagCount++;
            }
        }
    }
    return flagCount;
}
int GameState::getMineCount() {
    int mineCount = 0;
    for (int i = 0; i < board.size(); i++) {
        for (int j = 0; j < board[i].size(); j++) {
            if (board[i][j]->getState() != Tile::State::FLAGGED) {
                if (numBoard[i][j] == 1) {
                    mineCount++;
                }
            }
        }
    }
    return mineCount;
}
//i dont think i every used this. i forgot this was here. wouldve needed less friends if i used this
Tile* GameState::getTile(int x, int y) {
    return board[x][y];
}
GameState::PlayStatus GameState::getPlayStatus() {
    return status;
}
void GameState::setPlayStatus(PlayStatus _status) {
    status = _status;
}
//deletes tiles. thats the only thing i need to delete in this program
//cause sfml has a memory manager for sprites (supposedly)
GameState::~GameState() {
    for (int i = 0; i < board.size(); i++) {
        for (int j = 0; j < board[i].size(); j++) {
            delete (board[i][j]);
        }
    }
}