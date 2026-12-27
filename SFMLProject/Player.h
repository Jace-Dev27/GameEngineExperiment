#pragma once
#include <SFML/Graphics.hpp>
namespace Engine {

class Player
{

public:

enum PlayerDirection {
	Up,
	Down,
	Left,
	Right
};
float PLAYER_SPEED_ = 5.0f;
	// 1-arg constructor
	Player(const char* file_path, sf::RenderWindow &window);
	// Destructor
	~Player();

	void PlayerMovement(PlayerDirection dir);
private:
	void PlayerInit(sf::RenderWindow &window);


private:
	sf::Texture p_texture_;
	unsigned int p_sizex_;
	unsigned int p_sizey_;
public:
	sf::Sprite p_sprite_;
};

}

