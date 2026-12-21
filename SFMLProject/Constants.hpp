#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
const int SCREEN_WIDTH = 768;
const int SCREEN_HEIGHT = 512;
const float TILE_SIZE = 128.0f;
const sf::Vector2u SCREEN_SIZE(SCREEN_WIDTH, SCREEN_HEIGHT);
const float PLAYER_SPEED = 500.0f;
const float GRAVITY = 10.0f;
const sf::Color C_SELECTED(sf::Color(255, 255, 255, 200));
const sf::Color C_ORIGINAL(sf::Color(255, 255, 255, 255));