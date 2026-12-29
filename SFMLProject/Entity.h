#pragma once
#include <SFML/Graphics.hpp>
namespace Engine {

class Entity
{

public:

enum EntityDirection {
	Up,
	Down,
	Left,
	Right
};

float ENTITY_SPEED_ = 5.0f;
	// 1-arg constructor
	Entity(const char* file_path, sf::RenderWindow &window);
	// Destructor
	~Entity() = default;

	void EntityMovement(EntityDirection dir);
	void EntityAttack(float dmg, Entity &receiver);
	bool isAlive();
private:
	void EntityInit(sf::RenderWindow &window);


private:
	sf::Texture e_texture_;
	unsigned int e_sizex_;
	unsigned int e_sizey_;
public:
	sf::Sprite e_sprite_;
	float e_health;
};

}

