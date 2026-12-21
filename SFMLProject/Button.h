#pragma once
#include <SFML/Graphics.hpp>
namespace Engine {

class Button {
public:
	// file to texture constructor
	Button(const char* file_path, sf::RenderWindow &window);
	// texture constructor
	Button(sf::Texture texture, sf::RenderWindow &window);
	~Button();

private:
	// Creates Button, Center's it's Sprite, and Creates Bounding Box
	void ButtonInit(sf::RenderWindow &window);
	// Appearance Members
	sf::Texture b_texture_;
// Variables
public:
	sf::Sprite b_sprite_;
private:
	unsigned int b_sizex_;
	unsigned int b_sizey_;
	// Logic Members
public:
	bool b_selected_;
	// Collision Members (Default Constructor Called)
private:
	sf::FloatRect b_bounds_;
public:
	sf::RectangleShape b_collisionbox_;
};

}

