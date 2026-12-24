#include "TileMapEditorUI.h"
#include <iostream>
namespace Engine {

	// Need to figure out how to error handle an incorrect file path within initalizer list
	// buttons are loaded from a passed in texture pallet since they must be on a stack, eventually
	// I aim to grant users the ability to import textures
	TileMapEditorUI::TileMapEditorUI(const char* brush_file_path, const char* save_file_path, std::vector<sf::Texture>& texture_pallet, sf::RenderWindow& window) :
		ui_texture_(brush_file_path),
		ui_save_(save_file_path),
		ui_sizex_(ui_texture_.getSize().x),
		ui_sizey_(ui_texture_.getSize().y),
		ui_sprite_(ui_texture_),
		b_save_(ui_save_, window),
		b_one_(texture_pallet[0], window),
		b_two_(texture_pallet[1], window),
		b_three_(texture_pallet[2], window),
		b_four_(texture_pallet[0], window),
		current_status_(BrushStatus::None)
	{
		TileMapEditorUI_init(window, texture_pallet);
	}

	TileMapEditorUI::~TileMapEditorUI() {

	}


	void TileMapEditorUI::TileMapEditorUI_init(sf::RenderWindow& window, std::vector<sf::Texture>& texture_pallet) {
		// initalizes the appearance of the tile pallet access UI



		ui_sprite_.setScale({ 2.0f, 2.0f });
		ui_sprite_.setOrigin(ui_sprite_.getLocalBounds().getCenter());
		ui_sprite_.setPosition({ SCREEN_WIDTH - 59.0f, SCREEN_HEIGHT / 2.0 });

		b_save_.b_sprite_.scale({ 0.10f, 0.10f });
		b_save_.b_sprite_.setPosition({ 26.0f, 26.0f });
		b_save_.b_collisionbox_.setSize(b_save_.b_sprite_.getGlobalBounds().size);
		b_save_.b_collisionbox_.setPosition(b_save_.b_sprite_.getGlobalBounds().position);

		b_one_.b_sprite_.scale({ 0.22f, 0.22f });
		b_one_.b_sprite_.setPosition(ui_sprite_.getPosition());
		b_one_.b_sprite_.move({ 0.0f, -182.0f });
		b_one_.b_collisionbox_.setSize(b_one_.b_sprite_.getGlobalBounds().size);
		b_one_.b_collisionbox_.setPosition(b_one_.b_sprite_.getGlobalBounds().position);

		b_two_.b_sprite_.scale({ 0.22f, 0.22f });
		b_two_.b_sprite_.setPosition(ui_sprite_.getPosition());
		b_two_.b_sprite_.move({ 0.0f, -60.0f });
		b_two_.b_collisionbox_.setSize(b_two_.b_sprite_.getGlobalBounds().size);
		b_two_.b_collisionbox_.setPosition(b_two_.b_sprite_.getGlobalBounds().position);

		b_three_.b_sprite_.scale({ 0.22f, 0.22f });
		b_three_.b_sprite_.setPosition(ui_sprite_.getPosition());
		b_three_.b_sprite_.move({ 0.0f, 62.0f });
		b_three_.b_collisionbox_.setSize(b_three_.b_sprite_.getGlobalBounds().size);
		b_three_.b_collisionbox_.setPosition(b_three_.b_sprite_.getGlobalBounds().position);

		b_four_.b_sprite_.scale({ 0.22f, 0.22f });
		b_four_.b_sprite_.setPosition(ui_sprite_.getPosition());
		b_four_.b_sprite_.move({ 0.0f, 184.0f });
		b_four_.b_collisionbox_.setSize(b_four_.b_sprite_.getGlobalBounds().size);
		b_four_.b_collisionbox_.setPosition(b_four_.b_sprite_.getGlobalBounds().position);



	}

	void TileMapEditorUI::TileMapEditorUI_main(sf::RenderWindow& window) {
		window.draw(ui_sprite_);
		window.draw(b_save_.b_sprite_);
		window.draw(b_one_.b_sprite_);
		//window.draw(b_one_.b_collisionbox_);
		window.draw(b_two_.b_sprite_);
		window.draw(b_three_.b_sprite_);
		window.draw(b_four_.b_sprite_);

	}

	void TileMapEditorUI::setStatus(BrushStatus new_status_) {
		current_status_ = new_status_;
	}
	BrushStatus TileMapEditorUI::getStatus() {
		return current_status_;
	}
}
