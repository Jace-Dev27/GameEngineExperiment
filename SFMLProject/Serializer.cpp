#include "Serializer.h"

namespace Engine {
		Serializer::Serializer(const std::string& fp){
			fp_ = fp;
			serialized_data_ = json::object();
		}

		Serializer::~Serializer() {
		}


		void Serializer::LoadData(std::vector<std::unique_ptr<Entity>>& enemies, Entity & player) {
			std::ifstream istrm("Assets/EData/EngineData.json");
			// error check
			if (!istrm.is_open()) {
				std::abort();
			}

			serialized_data_ = json::parse(istrm);
			// add error checking
			auto player_pos_x = serialized_data_["player"]["pos_x"];
			auto player_pos_y = serialized_data_["player"]["pos_y"];
			float pos_x = player_pos_x;
			float pos_y = player_pos_y;

			int enemy_index = 0;
			for (const auto& e : enemies) {
				auto x = serialized_data_["enemy"][enemy_index]["e_pos_x"];
				auto y = serialized_data_["enemy"][enemy_index]["e_pos_y"];
				auto hp = serialized_data_["enemy"][enemy_index]["e_health"];
				float e_pos_x = x;
				float e_pos_y = y;
				int e_health = hp;

				e->e_sprite_.setPosition({ e_pos_x, e_pos_y });
				e->e_health = e_health;
				enemy_index++;
			}

			player.e_sprite_.setPosition({ pos_x, pos_y });
			istrm.close();
		}

		void Serializer::SaveData(std::vector<std::unique_ptr<Entity>>& enemies, Entity& player) {
			// open the stream
			std::ofstream ostrm(fp_);
			if (!ostrm.is_open()) {
				std::abort();
			}
			float pos_x = player.e_sprite_.getPosition().x;
			float pos_y = player.e_sprite_.getPosition().y;
			serialized_data_["player"]["pos_x"] = pos_x;
			serialized_data_["player"]["pos_y"] = pos_y;

			int enemy_index = 0;
			for (const auto& e : enemies) {
				float x = e->e_sprite_.getPosition().x;
				float y = e->e_sprite_.getPosition().y;
				int hp = e->e_health;

				serialized_data_["enemy"][enemy_index]["e_health"] = hp; 
				serialized_data_["enemy"][enemy_index]["e_pos_x"] = x;
				serialized_data_["enemy"][enemy_index]["e_pos_y"] = y;
				enemy_index++;
			}




			auto saved_json = serialized_data_;
			ostrm << saved_json;
			ostrm.close();
		}
}