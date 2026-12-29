#pragma once
#include "json.hpp"
#include <iostream>
#include <fstream>

#include "Entity.h"
using json = nlohmann::json;
namespace Engine {

	class Serializer {
	public:
		Serializer(const std::string& fp);

		~Serializer();

		void LoadData(std::vector<std::unique_ptr<Entity>>& enemies, Entity& player);
		void SaveData(std::vector<std::unique_ptr<Entity>>& enemies, Entity& player);
	private:
		std::string fp_;
		json serialized_data_;
	};
}