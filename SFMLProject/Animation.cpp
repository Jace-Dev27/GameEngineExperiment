#include "Animation.h"
#include "Player.h"

namespace Engine {

	void PlayerAnimation(sf::RenderWindow &window, std::vector<sf::Sprite>& animations, Engine::Player &player, Engine::Player::PlayerDirection dir) {
		// Tile Sheet of 32x32 sprite characters
		// WASD
		switch (dir) {
		case Engine::Player::Up:
			Engine::PlayerAnimationLoop(window, player, animations[0]);
			break;
		case Engine::Player::Left:
			// Place holder 0 is left, 1 is right
			Engine::PlayerAnimationLoop(window, player, animations[1]);
			break;
		case Engine::Player::Down:
			Engine::PlayerAnimationLoop(window, player, animations[2]);
			break;
		case Engine::Player::Right:
			Engine::PlayerAnimationLoop(window, player, animations[3]);
			break;
		}
	}

void PlayerAnimationLoop(sf::RenderWindow &window, Engine::Player &player, sf::Sprite &animation) {
	sf::IntRect slice = animation.getTextureRect();
	sf::Vector2i frame_offset(32, 0);
	slice.position = slice.position +  frame_offset;
	if (slice.position.x >= 128) { slice.position.x = 0;  }
	animation.setTextureRect(slice);
	player.p_sprite_.setTexture(animation.getTexture());
	player.p_sprite_.setTextureRect(animation.getTextureRect());
	//player.p_sprite_.scale({ 4.0, 4.0 });
}

















}
