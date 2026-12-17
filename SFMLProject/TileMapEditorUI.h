#pragma once
#include "Button.h"
#include "Constants.hpp"
namespace Engine {
class TileMapEditorUI {
public:
	// Initalize the UI Editor with textures and interactable UI elements
	TileMapEditorUI(const char* file_path, std::vector<sf::Texture> &texture_pallet, sf::RenderWindow &window);
	~TileMapEditorUI();
	// initializes the appearnce of the tile pallet UI
	void TileMapEditorUI_init(sf::RenderWindow &window, std::vector<sf::Texture>& texture_pallet);
	// handles the core logic for the tile map editor
	void TileMapEditorUI_main(sf::RenderWindow &window);
private:
	sf::Texture ui_texture_;
	int ui_sizex_;
	int ui_sizey_;
	// Display four of these textures
	Button b_one_;
	Button b_two_;
	Button b_three_;
	Button b_four_;
public:
	sf::Sprite ui_sprite_;
};
}

