#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include "Player.h"
#include "Button.h"
#include "TileManager.h"
#include "TextureLoader.h"

using std::cout;
using std::endl;
const sf::Vector2u SCREEN_SIZE(768, 512);
const float PLAYER_SPEED = 500.0f;
const float GRAVITY = 10.0f;
const sf::Color C_SELECTED(sf::Color(255, 255, 255, 200));
const sf::Color C_ORIGINAL(sf::Color(255, 255, 255, 255));

int main()
{
    // Base Window
    sf::RenderWindow window(sf::VideoMode(SCREEN_SIZE), "Main", sf::Style::None | sf::Style::Titlebar);
    sf::RenderWindow toolbox(sf::VideoMode({ 256, 256 }) ,"", sf::Style::None | sf::Style::Titlebar);
    toolbox.setPosition( window.getPosition() + sf::Vector2i({ 768,0 }) );

    int map_arr[ROWS][COLS];
    // Loads the Map Tile Set from MapData.txt
    tilemap_load(map_arr);
    tilemap_init(map_arr, window);


    std::vector<sf::Texture> textures;
    texture_init(textures);
    // Base tile
    sf::Sprite tile(textures[0]);

    sf::RectangleShape mouse(sf::Vector2f(10.0, 10.0));

    Engine::Player player_obj("Assets/mercy2.png");

    Engine::Button start_button("Assets/button_02.png", window);
    start_button.b_collisionbox_.setFillColor(sf::Color(0, 0, 0, 0));


    Engine::Button settings_button("Assets/button_01.png", window);
    settings_button.b_sprite_.move({ 0, 60.0f });
    settings_button.b_collisionbox_.move({ 0, 60.0f });
    settings_button.b_collisionbox_.setFillColor(sf::Color(0, 0, 0, 0));
    mouse.setFillColor(sf::Color::Red);
    // add a move function that moves both collision box and sprite

    Engine::Button quit_button("Assets/button_01.png", window);
    quit_button.b_sprite_.move({ 0, 120.0f });
    quit_button.b_collisionbox_.move({ 0, 120.0f });
    quit_button.b_collisionbox_.setFillColor(sf::Color(0, 0, 0, 0));


    mouse.setOrigin(sf::Vector2f(mouse.getSize().x / 2.0, mouse.getSize().y / 2.0));

    sf::Clock clock;

    sf::Time delta_time;

    // start off in menu
    bool menu_state = true;


    clock.start();
    bool debug_mode = false;

    // MAIN LOOP
    while (window.isOpen())
    {
        sf::Vector2i mouse_pos = sf::Mouse::getPosition(window);
        float mouse_pos_x = (float)mouse_pos.x;
        float mouse_pos_y = (float)mouse_pos.y;
        while (const std::optional event = window.pollEvent())
        {
            if (event ->is<sf::Event::Closed>())
                window.close();
            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (keyPressed->code == sf::Keyboard::Key::F3) {
                    debug_mode = !debug_mode;
                }
                if (keyPressed->code == sf::Keyboard::Key::I && debug_mode) {
                    cout << "x: " << mouse.getPosition().x;
                    cout << " y: " << mouse.getPosition().y << endl;
                }
                // Can ESC to menu
                if (keyPressed->code == sf::Keyboard::Key::Escape && !menu_state) {
                    std::cout << "Escape Pressed!" << std::endl;
                    menu_state = true;
                }
            }

            // This is used for one time click, not runtime
            if (const auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>()) {

            }
       }
        
        if (menu_state) {

            // Start Button
            if ( start_button.b_collisionbox_.getGlobalBounds().contains({mouse_pos_x, mouse_pos_y}) ) {
                // Slight transparent effect
                start_button.b_sprite_.setColor(C_SELECTED);

                if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
                menu_state = false;
                window.clear();
                // Need To free up memory, menu screen is gone
                continue;
                }
            } else {
                // Original transparency
                start_button.b_sprite_.setColor(C_ORIGINAL);
            }

            // Settings Button
            if (settings_button.b_collisionbox_.getGlobalBounds().contains({mouse_pos_x,mouse_pos_y })) {
                // Slight transparent effect
                settings_button.b_sprite_.setColor(C_SELECTED);

                if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
                    cout << "Opening Settings!" << endl;
                }
            }
            else {
                // Original transparency
               settings_button.b_sprite_.setColor(C_ORIGINAL);
            }

            // Quit
            if (quit_button.b_collisionbox_.getGlobalBounds().contains({ mouse_pos_x,mouse_pos_y })) {
                // Slight transparent effect
                quit_button.b_sprite_.setColor(C_SELECTED);

                if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
                    cout << "Quitting!" << endl;
                    window.close();
                }
            }
            else {
                // Original transparency
                settings_button.b_sprite_.setColor(C_ORIGINAL);
            }


            window.clear();

            window.draw(start_button.b_collisionbox_);
            window.draw(start_button.b_sprite_);

            //window.draw(settings_bound_box);
            window.draw(settings_button.b_collisionbox_);
            window.draw(settings_button.b_sprite_);

            window.draw(quit_button.b_collisionbox_);
            window.draw(quit_button.b_sprite_);

            window.display();

            if (toolbox.isOpen()) {
            toolbox.clear();

            toolbox.display();
            }
            continue;
        }
        
        delta_time = clock.restart();
        float dt = delta_time.asSeconds();

        if (debug_mode) {
            mouse.setPosition(static_cast<sf::Vector2f>(sf::Mouse::getPosition(window)));
        }

        window.clear();
        // Main Tile Map Function
        tile_main(tile, map_arr, textures, window);
        window.draw(mouse);
        window.display();

    }
}