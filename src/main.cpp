#include <SFML/Graphics.hpp>
#include "Game.hpp"
using namespace sf;
int main()
{
    VideoMode mode({800,700});
    RenderWindow window(mode,"Maze Escape");
    window.setFramerateLimit(60);
    Game game(window);
    game.run();
    return 0;
}