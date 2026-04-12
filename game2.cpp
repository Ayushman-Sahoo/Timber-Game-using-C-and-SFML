#include <SFML/Graphics.hpp>
#include <sstream>
#include <ctime>
#include <SFML/Audio.hpp>
#include <iostream>

using namespace sf;
using namespace std;

// ---------------- BRANCH SYSTEM ----------------
const int NUM_BRANCHES = 6;

enum class Side { LEFT, RIGHT, NONE };

Sprite branches[NUM_BRANCHES];
Side branchPositions[NUM_BRANCHES];

void updateBranches(int seed)
{
    for (int j = NUM_BRANCHES - 1; j > 0; j--)
        branchPositions[j] = branchPositions[j - 1];

    int r = rand() % 5;

    switch (r)
    {
        case 0: branchPositions[0] = Side::LEFT; break;
        case 1: branchPositions[0] = Side::RIGHT; break;
        default: branchPositions[0] = Side::NONE; break;
    }
}
// ------------------------------------------------

int main()
{
    srand((int)time(0));

    VideoMode vm(1920, 1080);
    RenderWindow window(vm, "Timber Game!!!");

    View view(FloatRect(0, 0, 1920, 1080));
    window.setView(view);

    // ---------------- BACKGROUND ----------------
    Texture textureBackground;
    if (!textureBackground.loadFromFile("graphics/background.png")) {
        cout << "Error loading background.png\n";
        return -1;
    }
    Sprite spriteBackground(textureBackground);

    // ---------------- TREE ----------------
    Texture textureTree;
    if (!textureTree.loadFromFile("graphics/tree.png")) {
        cout << "Error loading tree.png\n";
        return -1;
    }
    Sprite spriteTree(textureTree);
    spriteTree.setPosition(810, 0);

    // ---------------- CLOUD ----------------
    Texture textureCloud;
    if (!textureCloud.loadFromFile("graphics/cloud.png")) {
        cout << "Error loading cloud.png\n";
        return -1;
    }

    Sprite spriteCloud1(textureCloud);
    Sprite spriteCloud2(textureCloud);
    Sprite spriteCloud3(textureCloud);

    bool cloudActive1 = false, cloudActive2 = false, cloudActive3 = false;
    float cloudSpeed1 = 0, cloudSpeed2 = 0, cloudSpeed3 = 0;

    // ---------------- LOG ----------------
    Texture textureLog;
    if (!textureLog.loadFromFile("graphics/log.png")) {
        cout << "Error loading log.png\n";
        return -1;
    }
    Sprite spriteLog(textureLog);
    spriteLog.setPosition(810, 720);

    bool logActive = false;
    float logSpeedX = 0;
    float logSpeedY = -1500;

    // ---------------- PLAYER ----------------
    Texture texturePlayer;
    if (!texturePlayer.loadFromFile("graphics/player.png")) {
        cout << "Error loading player.png\n";
        return -1;
    }
    Sprite spritePlayer(texturePlayer);
    spritePlayer.setPosition(580, 720);

    // ---------------- RIP ----------------
    Texture textureRIP;
    if (!textureRIP.loadFromFile("graphics/rip.png")) {
        cout << "Error loading rip.png\n";
        return -1;
    }
    Sprite spriteRIP(textureRIP);
    spriteRIP.setPosition(3000, 860);

    // ---------------- AXE ----------------
    Texture textureAxe;
    if (!textureAxe.loadFromFile("graphics/axe.png")) {
        cout << "Error loading axe.png\n";
        return -1;
    }
    Sprite spriteAxe(textureAxe);
    spriteAxe.setPosition(700, 830);

    const float AXE_POSITION_LEFT = 700;
    const float AXE_POSITION_RIGHT = 1075;

    Side playerSide = Side::LEFT;
    bool acceptInput = false;

    // ---------------- BRANCH ----------------
    Texture textureBranch;
    if (!textureBranch.loadFromFile("graphics/branch.png")) {
        cout << "Error loading branch.png\n";
        return -1;
    }

    for (int i = 0; i < NUM_BRANCHES; i++)
    {
        branches[i].setTexture(textureBranch);
        branches[i].setOrigin(220, 20);
        branchPositions[i] = Side::NONE;
    }

    for (int i = 1; i <= 5; i++) updateBranches(i);
    branchPositions[5] = Side::NONE;

    // ---------------- BEE ----------------
    Texture textureBee;
    if (!textureBee.loadFromFile("graphics/bee.png")) {
        cout << "Error loading bee.png\n";
        return -1;
    }
    Sprite spriteBee(textureBee);

    bool beeActive = false;
    float beeSpeed = 0;

    // ---------------- AUDIO ----------------
    SoundBuffer chopBuffer;
    if (!chopBuffer.loadFromFile("sound/chop.wav")) {
        cout << "Error loading chop.wav\n";
        return -1;
    }
    Sound chop(chopBuffer);

    SoundBuffer deathBuffer;
    if (!deathBuffer.loadFromFile("sound/death.wav")) {
        cout << "Error loading death.wav\n";
        return -1;
    }
    Sound death(deathBuffer);

    SoundBuffer ootBuffer;
    if (!ootBuffer.loadFromFile("sound/out_of_time.wav")) {
        cout << "Error loading out_of_time.wav\n";
        return -1;
    }
    Sound outOfTime(ootBuffer);

    // ---------------- FONT ----------------
    Font font;
    if (!font.loadFromFile("font/KOMIKAP_.ttf")) {
        cout << "Error loading font\n";
        return -1;
    }

    // ---------------- UI ----------------
    Text scoreText, highText, messageText;
    scoreText.setFont(font);
    highText.setFont(font);
    messageText.setFont(font);

    scoreText.setCharacterSize(100);
    highText.setCharacterSize(100);
    messageText.setCharacterSize(75);

    scoreText.setFillColor(Color::Red);
    highText.setFillColor(Color::Blue);
    messageText.setFillColor(Color::Green);

    scoreText.setPosition(20, 20);
    highText.setPosition(20, 200);

    messageText.setString("Press Enter to Start");
    messageText.setPosition(960, 540);

    int score = 0;
    int maxScore = 0;

    RectangleShape timeBar;
    float timeBarStartWidth = 400;
    float timeRemaining = 6.0f;

    timeBar.setSize(Vector2f(timeBarStartWidth, 80));
    timeBar.setPosition(760, 980);

    bool paused = true;

    Clock clock;

    while (window.isOpen())
    {
        Time dt = clock.restart();

        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
                window.close();

            if (event.type == Event::KeyPressed && event.key.code == Keyboard::Enter)
            {
                paused = false;
                score = 0;
                timeRemaining = 6.0f;
                acceptInput = true;
                messageText.setString("");
            }
        }

        if (!paused)
        {
            timeRemaining -= dt.asSeconds();
            if (timeRemaining <= 0)
            {
                paused = true;
                messageText.setString("Out of Time!");
                outOfTime.play();
            }
        }

        stringstream ss;
        ss << "Score = " << score;
        scoreText.setString(ss.str());

        stringstream sm;
        sm << "HighScore = " << maxScore;
        highText.setString(sm.str());

        window.clear();
        window.draw(spriteBackground);
        window.draw(spriteTree);
        window.draw(spritePlayer);
        window.draw(spriteAxe);
        window.draw(scoreText);
        window.draw(highText);
        window.draw(timeBar);

        if (paused)
            window.draw(messageText);

        window.display();
    }

    return 0;
}