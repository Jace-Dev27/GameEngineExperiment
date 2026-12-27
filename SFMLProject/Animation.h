#pragma once
#include <SFML/Graphics.hpp>
#include "Player.h"

namespace Engine {

	void PlayerAnimation(sf::RenderWindow &window, std::vector<sf::Sprite>& animations, Engine::Player &player, Engine::Player::PlayerDirection dir);
	void PlayerAnimationLoop(sf::RenderWindow &window, Engine::Player& player, sf::Sprite& animation);
}