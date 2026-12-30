
#include "Game.hpp"
#include <random>
#include <cstdint>
#include <cmath>
#include <vector>

using namespace sf;
using namespace std;

void createTone(SoundBuffer& buffer, float frequency, float duration)
{
    const unsigned int sampleRate = 44100;
    unsigned int sampleCount = static_cast<unsigned int>(sampleRate * duration);

    vector<int16_t> samples(sampleCount);

    for (unsigned int i = 0; i < sampleCount; i++)
    {
        float time = static_cast<float>(i) / sampleRate;
        float fade = 1.f - (static_cast<float>(i) / sampleCount);
        float value = sin(2.f * 3.14159f * frequency * time);

        samples[i] = static_cast<int16_t>(value * fade * 12000);
    }

    vector<SoundChannel> channels = { SoundChannel::Mono };

    if (!buffer.loadFromSamples(
    samples.data(),
    samples.size(),
    1,
    sampleRate,
    channels
    ))
  {
      return;
  }

}

void Game::createSoundEffects()
{
    createTone(keyBuffer, 900.f, 0.15f);
    createTone(wallBuffer, 150.f, 0.20f);
    createTone(clickBuffer, 500.f, 0.08f);
    createTone(winBuffer, 700.f, 0.50f);
    createTone(gameOverBuffer, 180.f, 0.60f);

    keySound.setVolume(70.f);
    wallSound.setVolume(100.f);
    clickSound.setVolume(50.f);
    winSound.setVolume(70.f);
    gameOverSound.setVolume(70.f);
}

Game::Game(RenderWindow& gameWindow)
    : window(gameWindow), player(7.f)
{
    player.setFillColor(Color::Red);

    font.openFromFile("C:/Windows/Fonts/arial.ttf");

    hud.setCharacterSize(20);
    hud.setFillColor(Color::White);

    menu.setCharacterSize(32);
    menu.setFillColor(Color::White);

    createSoundEffects();
if (backgroundMusic.openFromFile("sounds/background.ogg"))
{
    backgroundMusic.setLooping(true);
    backgroundMusic.setVolume(50.f);
    backgroundMusic.setPitch(0.5f);
    backgroundMusic.play();
}
}

void Game::createMaze()
{
    walls.clear();
    int maze[13][19];
    bool visited[6][9] = {};

    for (int row = 0; row < 13; row++)
    {
        for (int col = 0; col < 19; col++)
        {
            maze[row][col] = 1;
        }
    }

    mt19937 randomEngine(100 + level);
    int dx[4] = {1, -1, 0, 0};
    int dy[4] = {0, 0, 1, -1};

    vector<Vector2i> path;
    int x = 0;
    int y = 0;

    visited[y][x] = true;
    maze[1][1] = 0;
    path.push_back({x, y});

    while (path.empty() == false)
    {
        x = path.back().x;
        y = path.back().y;
        vector<int> directions;

        for (int i = 0; i < 4; i++)
        {
            int nextX = x + dx[i];
            int nextY = y + dy[i];

            if (nextX >= 0 && nextX < 9 &&
                nextY >= 0 && nextY < 6)
            {
                if (visited[nextY][nextX] == false)
                {
                    directions.push_back(i);
                }
            }
        }

        if (directions.empty())
        {
            path.pop_back();
        }
        else
        {
            int randomIndex = randomEngine() % directions.size();
            int direction = directions[randomIndex];
            int nextX = x + dx[direction];
            int nextY = y + dy[direction];

            int row = 2 * y + 1;
            int col = 2 * x + 1;
            maze[row][col] = 0;
            maze[row + dy[direction]][col + dx[direction]] = 0;

            maze[2 * nextY + 1][2 * nextX + 1] = 0;
            visited[nextY][nextX] = true;
            path.push_back({nextX, nextY});
        }
    }

    for (int row = 0; row < 13; row++)
    {
        for (int col = 0; col < 19; col++)
        {
            if (maze[row][col] == 1)
            {
                RectangleShape wall({40.f, 40.f});
                wall.setFillColor(Color::White);
                float wallX = 20.f + col * 40.f;
                float wallY = 90.f + row * 40.f;

                wall.setPosition({wallX, wallY});
                walls.push_back(wall);
            }
        }
    }
}

void Game::createKeys()
{
    keys.clear();
    keyHandles.clear();

    CircleShape key(8.f);
    key.setFillColor(Color(255, 190, 0));

    RectangleShape handle({16.f, 4.f});
    handle.setFillColor(Color(255, 190, 0));

    key.setPosition({712.f, 142.f});
    handle.setPosition({724.f, 150.f});
    keys.push_back(key);
    keyHandles.push_back(handle);

    key.setPosition({72.f, 382.f});
    handle.setPosition({84.f, 390.f});
    keys.push_back(key);
    keyHandles.push_back(handle);

    key.setPosition({72.f, 542.f});
    handle.setPosition({84.f, 550.f});
    keys.push_back(key);
    keyHandles.push_back(handle);
}

void Game::startLevel()
{
    hearts = 3;
    collectedKeys = 0;
    timeLeft = 180.f;
    respawnTime = 0.f;

    playerHidden = false;
    home = false;
    instructions = false;
    levelSelect = false;
    paused = false;
    gameOver = false;
    levelComplete = false;

    player.setPosition({73.f, 143.f});
    exitDoor.setSize({32.f, 36.f});
    exitDoor.setPosition({704.f, 532.f});
    exitDoor.setFillColor(Color(160, 70, 220));

    doorInside.setSize({24.f, 28.f});
    doorInside.setPosition({708.f, 536.f});
    doorInside.setFillColor(Color(70, 35, 100));

    doorHandle.setRadius(3.f);
    doorHandle.setPosition({726.f, 548.f});
    doorHandle.setFillColor(Color::Yellow);

    createMaze();
    createKeys();
    clock.restart();
}

void Game::respawnPlayer()
{
    player.setPosition({73.f, 143.f});
    playerHidden = false;
    respawnTime = 0.f;
}

void Game::run()
{
    while (window.isOpen())
    {
        float dt = clock.restart().asSeconds();
        handleEvents();

        if (!window.isOpen())
        {
            break;
        }

        update(dt);
        draw();
    }
}

void Game::handleEvents()
{
    using Key = Keyboard::Key;

    while (auto event = window.pollEvent())
    {
        if (event->is<Event::Closed>())
        {
            window.close();
            return;
        }

        auto key = event->getIf<Event::KeyPressed>();

        if (key != nullptr)
        {
            Key k = key->code;

            if (home)
            {
                if (instructions)
                {
                    if (k == Key::H)
                        instructions = false;
                }
                else if (k == Key::Enter)
                {
                    home = false;
                    levelSelect = true;
                    selectedLevel = 1;
                }
                else if (k == Key::I)
                {
                    instructions = true;
                }
            }

            else if (levelSelect)
            {
                if (k == Key::Right && selectedLevel < unlockedLevel)
                    selectedLevel++;

                else if (k == Key::Left && selectedLevel > 1)
                    selectedLevel--;

                else if (k == Key::Enter)
                {
                    level = selectedLevel;
                    startLevel();
                }
                else if (k == Key::H)
                {
                    home = true;
                    levelSelect = false;
                }
            }

            else if (gameOver || levelComplete)
            {
                if (k == Key::R)
                    startLevel();

                else if (k == Key::H)
                {
                    home = true;
                    gameOver = false;
                    levelComplete = false;
                }
                else if (levelComplete && k == Key::N && level < 5)
                {
                    level++;
                    startLevel();
                }
            }

            else if (paused)
            {
                if (k == Key::P)
                    paused = false;

                else if (k == Key::R)
                    startLevel();

                else if (k == Key::H)
                {
                    paused = false;
                    home = true;
                }
            }

            else
            {
                if (k == Key::P)
                    paused = true;

                else if (k == Key::R)
                    startLevel();
            }
        }

        auto mouse = event->getIf<Event::MouseButtonPressed>();

        if (mouse != nullptr &&
            mouse->button == Mouse::Button::Left)
        {
            int x = mouse->position.x;
            int y = mouse->position.y;

            if (home && instructions)
            {
                instructions = false;
                clickSound.play();
            }
            else if (home)
            {
                if (x >= 300 && x <= 500 &&
                    y >= 280 && y <= 350)
                {
                    clickSound.play();
                    home = false;
                    levelSelect = true;
                    selectedLevel = 1;
                }

                else if (x >= 300 && x <= 500 &&
                         y >= 380 && y <= 450)
                {
                    clickSound.play();
                    instructions = true;
                }
                else if (x >= 300 && x <= 500 &&
                         y >= 480 && y <= 540)
                {
                    clickSound.play();
                    musicOn = !musicOn;
                }
            }
            else if (levelSelect)
            {
                for (int i = 1; i <= 5; i++)
                {
                    int bx = 120 + (i - 1) * 120;

                    if (x >= bx && x <= bx + 80 &&
                        y >= 300 && y <= 380 &&
                        i <= unlockedLevel)
                    {
                        clickSound.play();
                        selectedLevel = i;
                        level = i;
                        startLevel();
                        break;
                    }
                }
            }
        }
    }
}

void Game::update(float dt)
{
    if (!musicOn || (!home && !instructions && !levelSelect &&
    !paused && !gameOver && !levelComplete))
{
    backgroundMusic.pause();
}
else if (backgroundMusic.getStatus() != SoundSource::Status::Playing)
{
    backgroundMusic.play();
}
    if (home || instructions || levelSelect ||
        paused || gameOver || levelComplete)
    {
        return;
    }

    timeLeft = timeLeft - dt;

    if (timeLeft <= 0)
    {
        timeLeft = 0;
        gameOver = true;
        gameOverSound.play();
        return;
    }

    if (playerHidden)
    {
        respawnTime = respawnTime - dt;

        if (respawnTime <= 0)
        {
            respawnPlayer();
        }
        return;
    }

    float speed = 180;
    float moveX = 0;
    float moveY = 0;

    if (Keyboard::isKeyPressed(Keyboard::Key::Up))
    {
        moveY = -speed * dt;
    }

    if (Keyboard::isKeyPressed(Keyboard::Key::Down))
    {
        moveY = speed * dt;
    }

    if (Keyboard::isKeyPressed(Keyboard::Key::Left))
    {
        moveX = -speed * dt;
    }

    if (Keyboard::isKeyPressed(Keyboard::Key::Right))
    {
        moveX = speed * dt;
    }

    if (moveX != 0 && moveY != 0)
    {
        moveX = moveX * 0.7071f;
        moveY = moveY * 0.7071f;
    }

    Vector2f oldPosition = player.getPosition();
    player.move({moveX, moveY});

    for (int i = 0; i < walls.size(); i++)
    {
        auto playerBounds = player.getGlobalBounds();
        auto wallBounds = walls[i].getGlobalBounds();

        if (playerBounds.findIntersection(wallBounds))
        {
            player.setPosition(oldPosition);
            hearts--;

            wallSound.play();

            if (hearts <= 0)
            {
                hearts = 0;
                gameOver = true;
                gameOverSound.play();
            }
            else
            {
                playerHidden = true;
                respawnTime = 0.9f;
            }
            return;
        }
    }

    for (int i = 0; i < keys.size(); i++)
    {
        if (player.getGlobalBounds().findIntersection(keys[i].getGlobalBounds()) ||
            player.getGlobalBounds().findIntersection(keyHandles[i].getGlobalBounds()))
        {
            keys.erase(keys.begin() + i);
            keyHandles.erase(keyHandles.begin() + i);
            collectedKeys++;

            keySound.play();
            break;
        }
    }

    if (collectedKeys == 3)
    {
        exitDoor.setFillColor(Color(40, 200, 90));
    }

    auto playerBounds = player.getGlobalBounds();
    auto exitBounds = exitDoor.getGlobalBounds();

    if (collectedKeys == 3 &&
        playerBounds.findIntersection(exitBounds))
    {
        levelComplete = true;
        winSound.play();

        if (level == unlockedLevel && unlockedLevel < 5)
        {
            unlockedLevel++;
        }
    }
}

void Game::draw()
{
    window.clear(Color(20, 25, 40));
    menu.setFillColor(Color::White);
    menu.setCharacterSize(32);

    if (home)
    {
        menu.setString("MAZE ESCAPE");
        menu.setPosition({280.f, 140.f});
        window.draw(menu);

        if (instructions)
        {
            menu.setCharacterSize(22);
            menu.setString(
                "1. Arrow keys: For movement\n\n"
                "2. Don't touch the walls.\n\n"
                "3. Collect all 3 keys.\n\n"
                "4. Reach the exit to complete the level.\n\n"
                "5. P: Pause / Resume\n\n"
                "Click anywhere to go back."
            );
            menu.setPosition({120.f, 230.f});
            window.draw(menu);
        }
        else
        {
            RectangleShape button({200.f, 70.f});
            button.setFillColor(Color(40, 150, 90));
            button.setPosition({300.f, 280.f});
            window.draw(button);

            menu.setString("Play");
            menu.setPosition({365.f, 292.f});
            window.draw(menu);

            button.setFillColor(Color(50, 90, 160));
            button.setPosition({300.f, 380.f});
            window.draw(button);

            menu.setCharacterSize(24);
            menu.setString("Instructions");
            menu.setPosition({325.f, 398.f});
            window.draw(menu);

            button.setSize({200.f, 60.f});
            button.setFillColor(Color(120, 80, 150));
            button.setPosition({300.f, 480.f});
            window.draw(button);

            menu.setCharacterSize(22);
            menu.setString("Music: ON");

           if (backgroundMusic.getStatus() == SoundSource::Status::Paused)
            {
                menu.setString("Music: OFF");
            }

            menu.setPosition({345.f, 495.f});
            window.draw(menu);
        }
    }

    else if (levelSelect)
    {
        menu.setString("Select Level");
        menu.setPosition({310.f, 180.f});
        window.draw(menu);

        float x = 120.f;

        for (int i = 1; i <= 5; i++)
        {
            RectangleShape button({80.f, 80.f});
            button.setPosition({x, 300.f});

            if (i > unlockedLevel)
            {
                button.setFillColor(Color(70, 70, 70));
            }
            else if (i == selectedLevel)
            {
                button.setFillColor(Color(40, 150, 90));
            }
            else
            {
                button.setFillColor(Color(50, 90, 160));
            }

            window.draw(button);
            menu.setString(to_string(i));
            menu.setPosition({x + 30.f, 318.f});
            window.draw(menu);

            x = x + 120.f;
        }
    }

    else if (paused)
    {
        menu.setString("PAUSED");
        menu.setPosition({320.f, 130.f});
        window.draw(menu);

        menu.setCharacterSize(28);
        menu.setString(
            "P - Resume\n\n"
            "R - Restart\n\n"
            "H - Home"
        );
        menu.setPosition({300.f, 260.f});
        window.draw(menu);
    }

    else
    {
        for (int i = 0; i < walls.size(); i++)
        {
            window.draw(walls[i]);
        }

        for (int i = 0; i < keys.size(); i++)
        {
            window.draw(keyHandles[i]);
            window.draw(keys[i]);
        }

        window.draw(exitDoor);
        window.draw(doorInside);
        window.draw(doorHandle);

        hud.setCharacterSize(16);
        hud.setFillColor(Color::White);
        hud.setString("EXIT");
        hud.setPosition({704.f, 516.f});
        window.draw(hud);

        if (playerHidden == false)
        {
            window.draw(player);
        }
        else
        {
            int blink = (0.9f - respawnTime) / 0.15f;

            if (blink % 2 == 0)
            {
                window.draw(player);
            }
        }

        int seconds = timeLeft;
        int minutes = seconds / 60;
        int remainingSeconds = seconds % 60;

        string timeText = to_string(minutes) + ":";

        if (remainingSeconds < 10)
        {
            timeText = timeText + "0";
        }

        timeText = timeText + to_string(remainingSeconds);

        hud.setCharacterSize(20);
        hud.setString(
            "Level: " + to_string(level) +
            "     Hearts: " + to_string(hearts) +
            "     Keys: " + to_string(collectedKeys) +
            "/3     Time: " + timeText
        );

        hud.setPosition({20.f, 10.f});
        window.draw(hud);

        if (gameOver || levelComplete)
        {
            RectangleShape overlay({800.f, 650.f});
            overlay.setPosition({0.f, 0.f});
            overlay.setFillColor(Color(0, 0, 0, 150));
            window.draw(overlay);

            RectangleShape panel({400.f, 300.f});
            panel.setPosition({200.f, 180.f});
            panel.setFillColor(Color(20, 25, 40, 235));
            panel.setOutlineThickness(2.f);
            panel.setOutlineColor(Color::White);
            window.draw(panel);

            if (gameOver)
            {
                menu.setCharacterSize(32);
                menu.setFillColor(Color::Red);
                menu.setString("GAME OVER");
                menu.setPosition({295.f, 220.f});
                window.draw(menu);

                menu.setCharacterSize(26);
                menu.setFillColor(Color::White);
                menu.setString(
                    "R - Restart\n\n"
                    "H - Home"
                );

                menu.setPosition({320.f, 320.f});
                window.draw(menu);
            }

            else if (levelComplete)
            {
                menu.setCharacterSize(30);
                menu.setFillColor(Color::Green);

                if (level == 5)
                {
                    menu.setString("GAME COMPLETED!");
                    menu.setPosition({250.f, 210.f});
                }
                else
                {
                    menu.setString("LEVEL COMPLETE!");
                    menu.setPosition({260.f, 210.f});
                }

                window.draw(menu);

                menu.setCharacterSize(24);
                menu.setFillColor(Color::White);

                if (level < 5)
                {
                    menu.setString(
                        "N - Next Level\n\n"
                        "R - Restart\n\n"
                        "H - Home"
                    );
                }
                else
                {
                    menu.setString(
                        "R - Restart\n\n"
                        "H - Home"
                    );
                }

                menu.setPosition({310.f, 280.f});
                window.draw(menu);
            }
        }
    }

    window.display();
}
