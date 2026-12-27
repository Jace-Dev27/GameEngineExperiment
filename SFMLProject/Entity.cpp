#include "Entity.h"
#include <iostream>
namespace Engine {

	// 1-arg constructor
	Entity::Entity(const char* file_path, sf::RenderWindow& window) :
		e_texture_(file_path),
		e_sizex_(e_texture_.getSize().x),
		e_sizey_(e_texture_.getSize().y),
		e_health(100.0f),
		e_sprite_(e_texture_) {
		EntityInit(window);
	}

	Entity::~Entity() {
		std::cout << "Player Destroyed!" << std::endl;
	}

	void Entity::EntityInit(sf::RenderWindow& window) {
		e_sprite_.setOrigin({ e_sprite_.getLocalBounds().size / 2.0f});
	}

	void Entity::EntityAttack(float dmg, Entity &receiver) {
		// No need in attacking them if they are finished off
		if (!receiver.isAlive()) { return; }

		receiver.e_health -= dmg;
		receiver.e_sprite_.setColor(sf::Color::Red);

		if (receiver.e_health <= 0) {
			// Death Effect!
			receiver.e_sprite_.setColor(sf::Color(0, 0, 0, 100));
		}
	}

	bool Entity::isAlive() {
		if (e_health <= 0) {
			return false;
		}
		else {
			return true;
		}
	}


	void Entity::EntityMovement(Entity::EntityDirection dir) {
		switch (dir) {
		case Entity::Up:
			e_sprite_.move({ 0.0, -ENTITY_SPEED_ });
			break;
		case Entity::Left:
			e_sprite_.move({ -ENTITY_SPEED_, 0.0 });
			break;
		case Entity::Down:
			e_sprite_.move({ 0.0, ENTITY_SPEED_ });
			break;
		case Entity::Right:
			e_sprite_.move({ ENTITY_SPEED_, 0.0 });
			break;
		}
	}
}

