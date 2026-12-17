#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include "Player.h"
#include "Button.h"
#include "TileManager.h"
#include "TextureLoader.h"
#include "Constants.hpp"
#include "TileMapEditorUI.h"

using std::cout;
using std::endl;


int main()
{
	// Base Window
	sf::RenderWindow window(sf::VideoMode(SCREEN_SIZE), "Main", sf::Style::None | sf::Style::Titlebar);

	Engine::Button tile_01("Assets/TileMap/Tiles/Dirt.png", window);
	tile_01.b_sprite_.setPosition({ 0, 0 });
	tile_01.b_collisionbox_.setPosition({ 0, 0 });
	tile_01.b_collisionbox_.setFillColor(sf::Color::Red);

	

	int map_arr[ROWS][COLS];
	// Loads the Map Tile Set from MapData.txt
	Engine::tilemap_load(map_arr);
	Engine::tilemap_init(map_arr, window);
	sf::View player_view({0,0}, {256, 256});


	std::vector<sf::Texture> textures;
	texture_init(textures);
	// Base tile
	sf::Sprite tile(textures[0]);

	Engine::Player player_obj("Assets/mercy2.png", window);
	player_obj.p_sprite_.scale({ 0.25, 0.25 });

	Engine::Button start_button("Assets/button_02.png", window);
	start_button.b_collisionbox_.setFillColor(sf::Color(0, 0, 0, 0));


	Engine::Button settings_button("Assets/button_01.png", window);
	settings_button.b_sprite_.move({ 0, 60.0f });
	settings_button.b_collisionbox_.move({ 0, 60.0f });
	settings_button.b_collisionbox_.setFillColor(sf::Color(0, 0, 0, 0));
	// add a move function that moves both collision box and sprite

	Engine::Button quit_button("Assets/button_03.png", window);
	quit_button.b_sprite_.move({ 0, 120.0f });
	quit_button.b_collisionbox_.move({ 0, 120.0f });
	quit_button.b_collisionbox_.setFillColor(sf::Color(0, 0, 0, 0));

	sf::Clock clock;

	sf::Time delta_time;

	// start off in menu
	bool menu_state = true;
	bool gameplay_state = false;
	bool develop_state = false;






	// Developer Mode
	Engine::TileMapEditorUI tilemap_editor("Assets/ToolboxUI.png", textures, window);

	clock.start();

	// MAIN LOOP
	while (window.isOpen())
	{
		sf::Vector2i mouse_pos = sf::Mouse::getPosition(window);
		float mouse_pos_x = (float)mouse_pos.x;
		float mouse_pos_y = (float)mouse_pos.y;
		while (const std::optional event = window.pollEvent())
		{
			if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
				switch (keyPressed->code) {
				case sf::Keyboard::Key::Escape:
					if (!menu_state) {
						cout << "Opening Menu!" << endl;
						menu_state = true;
						gameplay_state = false;
						develop_state = false;
					}
					break;
				case sf::Keyboard::Key::W:
					player_obj.p_sprite_.move({ 0.0, -5.0 });
					break;
				case sf::Keyboard::Key::A:
					player_obj.p_sprite_.move({-5.0, 0.0});
					break;
				case sf::Keyboard::Key::S:
					player_obj.p_sprite_.move({ 0.0, 5.0 });
					break;
				case sf::Keyboard::Key::D:
					player_obj.p_sprite_.move({ 5.0, 0.0 });
					break;
				}
			}
		}

		if (menu_state) {
			// Start Button
			window.setView(window.getDefaultView());
			if (start_button.b_collisionbox_.getGlobalBounds().contains({ mouse_pos_x, mouse_pos_y })) {
				// Slight transparent effect
				start_button.b_sprite_.setColor(C_SELECTED);

				if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
					menu_state = false;
					gameplay_state = true;
					continue;
				}
			}
			else {
				// Original transparency
				start_button.b_sprite_.setColor(C_ORIGINAL);
			}

			// Settings Button
			if (settings_button.b_collisionbox_.getGlobalBounds().contains({ mouse_pos_x,mouse_pos_y })) {
				// Slight transparent effect
				settings_button.b_sprite_.setColor(C_SELECTED);

				if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
					menu_state = false;
					gameplay_state = false;
					develop_state = true;
					cout << "Opening Developer Mode!" << endl;
					continue;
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
				quit_button.b_sprite_.setColor(C_ORIGINAL);
			}


			window.clear();

			// Collision box only needs to be drawn if trying to debug
			window.draw(start_button.b_collisionbox_);
			window.draw(start_button.b_sprite_);

			//window.draw(settings_bound_box);
			window.draw(settings_button.b_collisionbox_);
			window.draw(settings_button.b_sprite_);

			window.draw(quit_button.b_collisionbox_);
			window.draw(quit_button.b_sprite_);
			window.display();
			continue;
		}

		if (gameplay_state) {
			delta_time = clock.restart();
			float dt = delta_time.asSeconds();

			player_view.setCenter(player_obj.p_sprite_.getPosition());
			window.setView(player_view);

			window.clear();
			Engine::tile_main(tile, map_arr, textures, window);
			window.draw(player_obj.p_sprite_);
			window.display();
			continue;
		}
		if (develop_state) {
			window.clear();
			Engine::tile_main(tile, map_arr, textures, window);
			tilemap_editor.TileMapEditorUI_main(window);
			window.display();
			continue;
		}
	}
}