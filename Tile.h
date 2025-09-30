#pragma once
#include <vector>
#include <SFML/Graphics.hpp>

//i hated this class the most and its obvious
//had to be very specific in how i initalized tiles and set neighborss
class GameState;
class Tile {
public:
    enum State{REVEALED, HIDDEN, FLAGGED, EXPLODED};
    Tile(sf::Vector2f position);
    sf::Vector2f getLocation();
    State getState();
    std::array<Tile*, 8>& getNeighbors();
    void setState(State _state);
    void setNeighbors(std::array<Tile*, 8> _neighbors);
    void onClickLeft();
    void onClickRight();
    void draw();
    void endGame();
protected:
    void revealNeighbors();
private:
    friend void restart();
    State state;
    sf::Vector2f _position;
    bool hasMine; //why did i write hasMine like this
    void getBoard(GameState* _state);
    bool checkIfClicked(sf::Vector2i mousePosition);
    friend void toggleDebugMode();
    friend void render();
    std::vector<std::vector<Tile*>>* boardptr;
    std::array<Tile*, 8> neighbors;
    static int tileCount;
    int thisTileCount;
    int width;
    int height;
    int finalCount;
    sf::Sprite* sprite;
    sf::Sprite* layeredSprite;
    sf::Texture hiddenTile;
    sf::Texture revealedTile;
    sf::Texture mine;
    sf::Texture flag;
    sf::Texture one;
    sf::Texture two;
    sf::Texture three;
    sf::Texture four;
    sf::Texture five;
    sf::Texture six;
    sf::Texture seven;
    sf::Texture eight;
    sf::Texture lose;
    friend class Toolbox;
    //apparently sfml cleans up memory for sprites so i didnt make a destructor
};
