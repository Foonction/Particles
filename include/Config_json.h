#pragma once

#include <nlohmann/json.hpp>
#include <fstream>
#include <string>
#include <filesystem>
#include "Settings.h"

using json = nlohmann::json;

inline std::vector<std::string> listConfigFiles() 
{
	std::vector<std::string> foundConfigs;

	for (const auto& entry : std::filesystem::directory_iterator("."))
	{
		std::string name = entry.path().filename().string();

		if (name.starts_with("config_") && name.ends_with(".json"))
		{
			foundConfigs.push_back(name);
		}
	}

	std::cout << "Found " << foundConfigs.size() << std::endl;

	for (size_t i = 0; i < foundConfigs.size(); i++)
	{
		std::cout << i + 1 << " - " << foundConfigs[i] <<std::endl;
	}
	return foundConfigs;
}

inline std::string getNextConfigName()
{
	int i = 1;
	while (true)
	{
		std::string name = "config_" + std::to_string(i) + ".json";
		if (!std::filesystem::exists(name))
		{
			return name;
		}
		i++;
	}
}

inline void saveConfig()
{
	std::string filename = getNextConfigName();
	json j;
	j["width"] = width;
	j["height"] = height;
	j["count_all"] = count_all;
	j["delay"] = delay;

	std::string tempFile = filename + ".tmp";
	std::ofstream out(tempFile);
	if (out.is_open())
	{
		out << j.dump(4);
		out.close();
		std::filesystem::rename(tempFile, filename);
	}
}

inline bool loadConfig(const std::string& filename)
{
	std::ifstream in(filename);
	if (!in.is_open()) return false;

	try
	{
		json j;
		in >> j;
		width = j.value("width", width);
		height = j.value("height", height);
		count_all = j.value("count_all", count_all);
		delay = j.value("delay", delay);
	}
	catch(...)
	{
		return false;
	}
}