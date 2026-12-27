#pragma once
#include <SFML/Graphics.hpp>
#include "Entity.h"

namespace Engine {

	void PlayerAnimation(sf::RenderWindow &window, std::vector<sf::Sprite>& animations, Engine::Entity &player, Engine::Entity::EntityDirection dir);
	void PlayerAnimationLoop(sf::RenderWindow &window, Engine::Entity& player, sf::Sprite& animation);
}