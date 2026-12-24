#pragma once
#include "Button.h"
#include "Constants.hpp"
namespace Engine {
enum class BrushStatus {
	None,
	Texture_one,
	Texture_two,
	Texture_three,
	Texture_four
};
class TileMapEditorUI {
public:
	// Initalize the UI Editor with textures and interactable UI elements
	TileMapEditorUI(const char* brush_file_path, const char* save_file_path, std::vector<sf::Texture> &texture_pallet, sf::RenderWindow &window);
	~TileMapEditorUI();
	// initializes the appearnce of the tile pallet UI
	void TileMapEditorUI_init(sf::RenderWindow &window, std::vector<sf::Texture>& texture_pallet);
	// handles the core logic for the tile map editor
	void TileMapEditorUI_main(sf::RenderWindow &window);
	void setStatus(BrushStatus new_status_);
	BrushStatus getStatus();

private:
	sf::Texture ui_texture_;
	sf::Texture ui_save_;
	int ui_sizex_;
	int ui_sizey_;
	// Display four of these textures
public:
	sf::Sprite ui_sprite_;
	Button b_save_;
	Button b_one_;
	Button b_two_;
	Button b_three_;
	Button b_four_;
	BrushStatus current_status_;
};
}

