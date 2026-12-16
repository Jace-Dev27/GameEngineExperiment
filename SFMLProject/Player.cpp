#include "Player.h"
#include <iostream>
namespace Engine {

	// 1-arg constructor
	Player::Player(const char* file_path, sf::RenderWindow& window) :
		p_texture_(file_path),
		p_sizex_(p_texture_.getSize().x),
		p_sizey_(p_texture_.getSize().y),
		p_sprite_(p_texture_) {
		PlayerInit(window);
	}

	Player::~Player() {
		std::cout << "Player Destroyed!" << std::endl;
	}

	void Player::PlayerInit(sf::RenderWindow& window) {
		p_sprite_.scale({ 0.75f, 0.75f });
		p_sprite_.setOrigin({ p_sizex_ / 2.0f, p_sizey_ / 2.0f });
	}
}

