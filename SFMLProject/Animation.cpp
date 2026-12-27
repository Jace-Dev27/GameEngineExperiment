#include "Animation.h"
#include "Entity.h"

namespace Engine {

	void PlayerAnimation(sf::RenderWindow &window, std::vector<sf::Sprite>& animations, Engine::Entity &player, Engine::Entity::EntityDirection dir) {
		// Tile Sheet of 32x32 sprite characters
		// WASD
		switch (dir) {
		case Engine::Entity::Up:
			Engine::PlayerAnimationLoop(window, player, animations[0]);
			break;
		case Engine::Entity::Left:
			// Place holder 0 is left, 1 is right
			Engine::PlayerAnimationLoop(window, player, animations[1]);
			break;
		case Engine::Entity::Down:
			Engine::PlayerAnimationLoop(window, player, animations[2]);
			break;
		case Engine::Entity::Right:
			Engine::PlayerAnimationLoop(window, player, animations[3]);
			break;
		}
	}

void PlayerAnimationLoop(sf::RenderWindow &window, Engine::Entity &player, sf::Sprite &animation) {
	sf::IntRect slice = animation.getTextureRect();
	sf::Vector2i frame_offset(32, 0);
	slice.position = slice.position +  frame_offset;
	if (slice.position.x >= 128) { slice.position.x = 0;  }
	animation.setTextureRect(slice);
	player.e_sprite_.setTexture(animation.getTexture());
	player.e_sprite_.setTextureRect(animation.getTextureRect());
	player.e_sprite_.setOrigin({ player.e_sprite_.getLocalBounds().size / 2.0f });
}

















}
