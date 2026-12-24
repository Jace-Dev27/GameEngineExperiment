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
	// Initial load, uses default map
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


	Engine::Button edit_button("Assets/button_04.png", window);
	edit_button.b_sprite_.move({ 0, 60.0f });
	edit_button.b_collisionbox_.move({ 0, 60.0f });

	// add a move function that moves both collision box and sprite

	Engine::Button quit_button("Assets/button_03.png", window);
	quit_button.b_sprite_.move({ 0, 180.0f });
	quit_button.b_collisionbox_.move({ 0, 180.0f });

	Engine::Button load_button("Assets/button_05.png", window);
	load_button.b_sprite_.move({ 0, 120.0f });
	load_button.b_collisionbox_.move({ 0, 120.0f });

	sf::Clock clock;

	sf::Time delta_time;

	// start off in menu
	bool menu_state = true;
	bool gameplay_state = false;
	bool develop_state = false;






	// Developer Mode
	Engine::TileMapEditorUI tilemap_editor("Assets/ToolboxUI.png", "Assets/SaveIcon.png", textures, window);
	sf::View editor_view(window.getDefaultView());

	clock.start();

	// MAIN LOOP
	while (window.isOpen())
	{
		sf::Vector2i pixel_pos = sf::Mouse::getPosition(window);
		sf::Vector2f mouse_pos = window.mapPixelToCoords(pixel_pos);
		// UI is drawn based on default window view
		sf::Vector2f mouse_pos_UI = window.mapPixelToCoords(pixel_pos, window.getDefaultView());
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
					} //6 1 10 6 4 6 1
					break;
				case sf::Keyboard::Key::W:
					if (gameplay_state) { player_obj.p_sprite_.move({ 0.0, -5.0 }); }
					if (develop_state) { editor_view.move({ 0.0, -10.0 }); }
					break;
				case sf::Keyboard::Key::A:
					if (gameplay_state) { player_obj.p_sprite_.move({ -5.0, 0.0 }); }
					if (develop_state) { editor_view.move({ -10.0, 0.0 }); }
					break;
				case sf::Keyboard::Key::S:
					if (gameplay_state) { player_obj.p_sprite_.move({ 0.0, 5.0 }); }
					if (develop_state) { editor_view.move({ 0.0, 10.0 }); }
					break;
				case sf::Keyboard::Key::D:
					if (gameplay_state) { player_obj.p_sprite_.move({ 5.0, 0.0 }); }
					if (develop_state) { editor_view.move({ 10.0, 0.0 }); }
					break;
				}
			}
			if (const auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>()) {
				if (menu_state) {
					if (load_button.b_collisionbox_.getGlobalBounds().contains(mouse_pos)) {
						cout << "Loading User Provided Map!" << endl;
						Engine::tilemap_load(map_arr, "Assets/TileMap/UserMapData.txt");
					}

				}
				if (develop_state) {
					if (tilemap_editor.b_save_.b_collisionbox_.getGlobalBounds().contains(mouse_pos_UI)) {
						tilemap_editor.b_save_.b_selected_ = !tilemap_editor.b_save_.b_selected_;
						Engine::tilemap_save(map_arr);
					}
					if (tilemap_editor.b_one_.b_collisionbox_.getGlobalBounds().contains(mouse_pos_UI)) {
						tilemap_editor.b_one_.b_selected_ = !tilemap_editor.b_one_.b_selected_;
						tilemap_editor.setStatus(Engine::BrushStatus::Texture_one);
					}
					if (tilemap_editor.b_two_.b_collisionbox_.getGlobalBounds().contains(mouse_pos_UI)) {
						tilemap_editor.b_two_.b_selected_ = !tilemap_editor.b_two_.b_selected_;
						tilemap_editor.setStatus(Engine::BrushStatus::Texture_two);
					}
					if (tilemap_editor.b_three_.b_collisionbox_.getGlobalBounds().contains(mouse_pos_UI)) {
						tilemap_editor.b_three_.b_selected_ = !tilemap_editor.b_three_.b_selected_;
						tilemap_editor.setStatus(Engine::BrushStatus::Texture_three);
					}
					if (tilemap_editor.b_four_.b_collisionbox_.getGlobalBounds().contains(mouse_pos_UI)) {
						tilemap_editor.b_four_.b_selected_ = !tilemap_editor.b_four_.b_selected_;
						tilemap_editor.setStatus(Engine::BrushStatus::Texture_four);
					}
					if (tilemap_editor.getStatus() == Engine::BrushStatus::None) {
						continue;
					}
				}
			}
			if (const auto* mouseMoved = event->getIf<sf::Event::MouseMoved>()) {
				// Figure out some way to handle events better based on mode, maybe move the
				// state branches into their own file
				if (menu_state) {
					load_button.b_sprite_.setColor(
						load_button.b_collisionbox_
						.getGlobalBounds()
						.contains(mouse_pos) ? C_SELECTED : C_ORIGINAL);
				}
				if (develop_state) {

				tilemap_editor.b_one_.b_sprite_.setColor(
					tilemap_editor.b_one_.b_collisionbox_
					.getGlobalBounds()
					.contains(mouse_pos_UI) ? C_SELECTED : C_ORIGINAL);
				tilemap_editor.b_two_.b_sprite_.setColor(
					tilemap_editor.b_two_.b_collisionbox_
					.getGlobalBounds()
					.contains(mouse_pos_UI) ? C_SELECTED : C_ORIGINAL);
				tilemap_editor.b_three_.b_sprite_.setColor(
					tilemap_editor.b_three_.b_collisionbox_
					.getGlobalBounds()
					.contains(mouse_pos_UI) ? C_SELECTED : C_ORIGINAL);
				tilemap_editor.b_four_.b_sprite_.setColor(
					tilemap_editor.b_four_.b_collisionbox_
					.getGlobalBounds()
					.contains(mouse_pos_UI) ? C_SELECTED : C_ORIGINAL);
				}
			}
			if (const auto* mouseScrolled = event->getIf<sf::Event::MouseWheelScrolled>()) {
				if (develop_state) {
					(mouseScrolled->delta > 0) ? editor_view.zoom(0.9) : editor_view.zoom(1.1);
				}
			}
		}

		if (menu_state) {
			// Start Button
			window.setView(window.getDefaultView());
			if (start_button.b_collisionbox_.getGlobalBounds().contains(mouse_pos)) {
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

			// Edit Button
			if (edit_button.b_collisionbox_.getGlobalBounds().contains(mouse_pos)) {
				// Slight transparent effect
				edit_button.b_sprite_.setColor(C_SELECTED);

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
				edit_button.b_sprite_.setColor(C_ORIGINAL);
			}

			// Quit
			if (quit_button.b_collisionbox_.getGlobalBounds().contains(mouse_pos)) {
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

			window.draw(start_button.b_sprite_);
			window.draw(edit_button.b_sprite_);
			window.draw(quit_button.b_sprite_);
			window.draw(load_button.b_sprite_);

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
			if (tilemap_editor.getStatus() != Engine::BrushStatus::None && sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
				int row = mouse_pos.y / TILE_SIZE;
				int col = mouse_pos.x / TILE_SIZE;
				// Prevents accidental drawing while selecting a brush
				if (row > ROWS || row < 0 || col > COLS || col < 0) {
					continue;
			    }
				switch (tilemap_editor.current_status_) {
				case Engine::BrushStatus::Texture_one:
					map_arr[row][col] = 0;
					break;
				case Engine::BrushStatus::Texture_two:
					map_arr[row][col] = 1;
					break;
				case Engine::BrushStatus::Texture_three:
					map_arr[row][col] = 2;
					break;
				case Engine::BrushStatus::Texture_four:
					map_arr[row][col] = 0;
					break;
				}
			}
			window.clear();
			window.setView(editor_view);
			Engine::tile_main(tile, map_arr, textures, window);
			window.setView(window.getDefaultView());
			tilemap_editor.TileMapEditorUI_main(window);
			window.setView(editor_view);
			window.display();
			continue;
		}
	}
}