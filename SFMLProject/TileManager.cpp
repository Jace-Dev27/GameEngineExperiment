#include "TileManager.h"
#include "Constants.hpp"
#include <iostream>
#include <fstream>
#include <vector>


namespace Engine {

int screen_tile_width = 0;
int screen_tile_height = 0;
const float TILE_SIZE = 128.0f;


void tile_main(sf::Sprite tile, int (&map_arr)[ROWS][COLS], std::vector<sf::Texture> &textures,sf::RenderWindow &window) {
	for (int i = 0; i < ROWS; i++) {
		for (int j = 0; j < COLS; j++) {
			int text_id = map_arr[i][j];
			tile.setTexture(textures[text_id]);
			tile.setPosition({ j * TILE_SIZE, i * TILE_SIZE });
			window.draw(tile);
		}
	}
}

void tilemap_init(int (&map_arr)[ROWS][COLS], sf::Window &window) {
	// W for horizontal tiles
	// H for vertical tiles
	screen_tile_width = window.getSize().x / 128.0f;
	screen_tile_height = window.getSize().y / 128.0f;
	// Base Map
	tilemap_load(map_arr, "Assets/TileMap/MapData.txt");
}

void tilemap_load(int (&map_arr)[ROWS][COLS], const char* map_file_path) {
	// Grab Tile Data Json
	std::ifstream input_file(map_file_path);
	if (!input_file.is_open()) {
		std::cerr << "File Could Not Open !" << std::endl;
		return;
	}
	// For now maps default at 10 x 10, no dynamic size
	for (int i = 0; i < ROWS; i++) {
		for (int j = 0; j < COLS; j++) {
			input_file >> map_arr[i][j];
		}
	}
	input_file.close();

}

void tilemap_save(int(&map_arr)[ROWS][COLS]) {
	std::cout << "Saving Tile Data!" << std::endl;
	std::ofstream map_outputFile("Assets/TileMap/UserMapData.txt");
	for (int i = 0; i < ROWS; i++) {
		for (int j = 0; j < COLS; j++) {
			int text_id = map_arr[i][j];
			map_outputFile << text_id << " ";
		}
		map_outputFile << "\n";
	}
	
}

}





