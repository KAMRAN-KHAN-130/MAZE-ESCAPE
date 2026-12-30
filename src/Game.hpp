
#ifndef GAME_HPP
#define GAME_HPP

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
using namespace sf;
using namespace std;

class Game
{
private:
    RenderWindow& window;
    CircleShape player;
    RectangleShape exitDoor;
    Font font;
    Text hud{font};
    Text menu{font};
    Clock clock;

    vector<RectangleShape> walls;
    vector<CircleShape> keys;

    int hearts = 3;
    int collectedKeys = 0;
    int level = 1;
    int unlockedLevel = 1;
    int selectedLevel = 1;

    float timeLeft = 180.f;
    float respawnTime = 0.f;

    bool home = true;
    bool instructions = false;
    bool levelSelect = false;
    bool paused = false;
    bool gameOver = false;
    bool levelComplete = false;
    bool playerHidden = false;

    void createMaze();
    void createKeys();
    void startLevel();
    void respawnPlayer();

public:
    Game(RenderWindow& gameWindow);

    void run();
    void handleEvents();
    void update(float dt);
    void draw();
};

#endif
