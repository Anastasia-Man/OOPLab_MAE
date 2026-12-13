#ifndef SAVE_MANAGER_H
#define SAVE_MANAGER_H
#include "Level.h"
#include "DifficultySettings.h"
#include <list>
#include <string>
class SaveManager
{
public:
	bool save(const std::string& path, const std::string& mode, int number,
		bool activeTurn, int viewMode, const Level& level,
		const DifficultySettings& difficulty = DifficultySettings()) const;
	bool load(const std::string& path, const std::string& expectedMode,
		int limit, int& number, bool& activeTurn, int& viewMode,
		std::list<Level>& levels, DifficultySettings& difficulty) const;
	bool load(const std::string& path, const std::string& expectedMode,
		int limit, int& number, bool& activeTurn, int& viewMode,
		std::list<Level>& levels) const;
	bool readMode(const std::string& path, std::string& mode) const;
};
#endif