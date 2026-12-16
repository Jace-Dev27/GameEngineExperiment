#pragma once
#include <SFML/Graphics.hpp>
namespace Engine {

class Player
{

public:
float PLAYER_SPEED_ = 500.0f;
	// 1-arg constructor
	Player(const char* file_path, sf::RenderWindow &window);
	// Destructor
	~Player();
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

