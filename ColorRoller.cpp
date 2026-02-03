#include <SFML/Graphics.hpp>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <sstream>

using namespace sf;

enum GameState {
    MENU,
    PLAY,
    GAME_OVER
};


struct Platform {
    RectangleShape body;
    Color color;
};

Platform createPlatform(float x, float y, float width, Color c) {
    Platform p;
    p.body = RectangleShape(Vector2f(width, 20.f));
    p.body.setPosition(x, y);
    p.color = c;
    p.body.setFillColor(c);
    return p;
}


struct Button {
    RectangleShape body;
    Text text;
};

bool isHovered(Button& b, RenderWindow& window) {
    Vector2f mouse = window.mapPixelToCoords(Mouse::getPosition(window));
    return b.body.getGlobalBounds().contains(mouse);
}


Color getRandomPlatformColor(const std::vector<Platform>& platforms) {
    int idx = rand() % platforms.size();
    return platforms[idx].color;
}


int main() {
    srand(static_cast<unsigned int>(time(0)));
    RenderWindow window(VideoMode(800, 600), "Color Roller");
    window.setFramerateLimit(60);

    Font font;
    if (!font.loadFromFile("/System/Library/Fonts/Supplemental/Arial.ttf"))
        return 1;

    GameState state = MENU;

 
    RectangleShape player(Vector2f(50.f, 50.f));
    float playerSpeedX = 5.f;
    float playerSpeedY = 0.f;
    float gravity = 0.6f;
    bool onGround = true;

    
    CircleShape leftEye(7.f), rightEye(7.f);
    leftEye.setFillColor(Color::Black);
    rightEye.setFillColor(Color::Black);

    CircleShape leftBlick(3.f), rightBlick(3.f);
    leftBlick.setFillColor(Color::White);
    rightBlick.setFillColor(Color::White);

 
    RectangleShape mouth(Vector2f(20.f, 5.f));
    mouth.setFillColor(Color::Black);

    
    std::vector<Platform> platforms;
    float startX = 100.f;
    float startY = 500.f;
    float stepX = 120.f;
    float stepY = 80.f;

    platforms.push_back(createPlatform(startX, startY, 200.f, Color::Blue));
    platforms.push_back(createPlatform(startX + stepX, startY - stepY, 200.f, Color::Red));
    platforms.push_back(createPlatform(startX + stepX*2, startY - stepY*2, 200.f, Color::Green));
    platforms.push_back(createPlatform(startX + stepX*3, startY - stepY*3, 200.f, Color(128,0,128)));
    platforms.push_back(createPlatform(startX + stepX*4, startY - stepY*4, 200.f, Color(255,105,180)));

    
    player.setPosition(startX + 75.f, startY - 50.f);
    Color playerColor = getRandomPlatformColor(platforms);
    player.setFillColor(playerColor);

    float jumpTimeLimit = 6.f;
    sf::Clock jumpClock;
    bool timerActive = true;

    
    Text timerText("", font, 28);
    timerText.setFillColor(Color::Yellow);
    timerText.setPosition(10.f, 10.f);

    Text gameOver("GAME OVER!\nPress SPACE", font, 36);
    gameOver.setPosition(180.f, 260.f);

 
    Text title("COLOR ROLLER", font, 48);
    title.setFillColor(Color::White);
    title.setPosition(200.f, 120.f);

    Button startBtn, exitBtn;
    startBtn.body.setSize(Vector2f(220.f, 60.f));
    startBtn.body.setPosition(290.f, 260.f);
    startBtn.body.setFillColor(Color(160, 210, 255));
    startBtn.text.setFont(font);
    startBtn.text.setString("START");
    startBtn.text.setCharacterSize(28);
    startBtn.text.setFillColor(Color::White);
    startBtn.text.setPosition(355.f, 272.f);

    exitBtn.body.setSize(Vector2f(220.f, 60.f));
    exitBtn.body.setPosition(290.f, 340.f);
    exitBtn.body.setFillColor(Color(140, 190, 240));
    exitBtn.text.setFont(font);
    exitBtn.text.setString("EXIT");
    exitBtn.text.setCharacterSize(28);
    exitBtn.text.setFillColor(Color::White);
    exitBtn.text.setPosition(365.f, 352.f);

  
    VertexArray background(Quads, 4);
    background[0].position = {0, 0};
    background[1].position = {800, 0};
    background[2].position = {800, 600};
    background[3].position = {0, 600};
    background[0].color = Color(200, 230, 255);
    background[1].color = Color(200, 230, 255);
    background[2].color = Color(140, 190, 255);
    background[3].color = Color(140, 190, 255);

    sf::Clock deltaClock;

    while (window.isOpen()) {
        float dt = deltaClock.restart().asSeconds();

        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (state == MENU && event.type == sf::Event::MouseButtonPressed &&
                event.mouseButton.button == sf::Mouse::Left) {
                if (isHovered(startBtn, window)) {
                    player.setPosition(startX + 75.f, startY - 50.f);
                    playerSpeedY = 0;
                    onGround = true;
                    playerColor = getRandomPlatformColor(platforms);
                    player.setFillColor(playerColor);
                    jumpClock.restart();
                    timerActive = true;
                    state = PLAY;
                }
                if (isHovered(exitBtn, window)) window.close();
            }

            if (state == GAME_OVER && event.type == sf::Event::KeyPressed &&
                event.key.code == sf::Keyboard::Space) {
                state = MENU;
            }
        }

      
        if (state == PLAY) {
           
            if (Keyboard::isKeyPressed(Keyboard::Left)) player.move(-playerSpeedX, 0);
            if (Keyboard::isKeyPressed(Keyboard::Right)) player.move(playerSpeedX, 0);
            if (Keyboard::isKeyPressed(Keyboard::Space) && onGround) {
                playerSpeedY = -10.f;
                onGround = false;
            }

           
            playerSpeedY += gravity;
            player.move(0, playerSpeedY);

         
            onGround = false;

            for (auto& p : platforms) {
                FloatRect playerBounds = player.getGlobalBounds();
                FloatRect platBounds = p.body.getGlobalBounds();

                
                FloatRect playerFeet(playerBounds.left, playerBounds.top + playerBounds.height - 5.f,
                                     playerBounds.width, 5.f);

                if (playerFeet.intersects(platBounds) && playerSpeedY >= 0.f) {
                    player.setPosition(playerBounds.left, platBounds.top - playerBounds.height);
                    playerSpeedY = 0.f;
                    onGround = true;

                    if (playerColor == p.color) {
                        
                        playerColor = getRandomPlatformColor(platforms);
                        player.setFillColor(playerColor);
                        jumpClock.restart();
                    }
                }
            }

           
            float timeLeft = jumpTimeLimit - jumpClock.getElapsedTime().asSeconds();
            if (timeLeft <= 0.f) {
                playerColor = getRandomPlatformColor(platforms);
                player.setFillColor(playerColor);
                jumpClock.restart();
                timeLeft = jumpTimeLimit;
            }

            std::stringstream ss;
            ss << "Time: " << (int)timeLeft;
            timerText.setString(ss.str());

            if (player.getPosition().y > 600) state = GAME_OVER;
        }

        
        window.clear();
        window.draw(background);

        if (state == MENU) {
            window.draw(title);
            window.draw(startBtn.body);
            window.draw(startBtn.text);
            window.draw(exitBtn.body);
            window.draw(exitBtn.text);
        } else if (state == PLAY) {
            for (auto& p : platforms) window.draw(p.body);
            window.draw(player);

            sf::Vector2f pos = player.getPosition();
            leftEye.setPosition(pos.x + 10.f, pos.y + 12.f);
            rightEye.setPosition(pos.x + 33.f, pos.y + 12.f);
            leftBlick.setPosition(pos.x + 12.f, pos.y + 14.f);
            rightBlick.setPosition(pos.x + 35.f, pos.y + 14.f);

            mouth.setPosition(pos.x + 15.f, pos.y + 35.f);

            window.draw(leftEye);
            window.draw(rightEye);
            window.draw(leftBlick);
            window.draw(rightBlick);
            window.draw(mouth);

            window.draw(timerText);
        } else if (state == GAME_OVER) {
            window.draw(gameOver);
        }

        window.display();
    }

    return 0;
}
