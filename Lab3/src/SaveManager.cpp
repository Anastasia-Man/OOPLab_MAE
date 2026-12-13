#include "SaveManager.h"
#include "Constants.h"
#include <cstdio>
#include <fstream>
#include <filesystem>
#include <system_error>
#include <limits>
#include <sstream>

bool SaveManager::save(const std::string& path, const std::string& mode, int number,
	bool activeTurn, int viewMode, const Level& level,
	const DifficultySettings& difficulty) const
{
	if (path.empty() || number < 1 || viewMode < 0 || viewMode >= Constants::SaveManager::VIEW_MODES)
	{
		return false;
	}
	std::string temporary = path + ".tmp";
	{
		std::ofstream output(temporary, std::ios::trunc);
		if (!output)
		{
			return false;
		}
		output << "ROBOTGAME3D " << mode << ' ' << number << ' '
			<< (activeTurn ? 1 : 0) << ' ' << viewMode << ' '
			<< difficulty.getDifficulty() << ' ' << difficulty.getModifiers() << '\n';
		level.save(output);
		output.flush();
		if (!output)
		{
			std::remove(temporary.c_str());
			return false;
		}
	}
	if (std::rename(temporary.c_str(), path.c_str()) == 0)
	{
		return true;
	}
	std::error_code error;
	if (!std::filesystem::is_regular_file(path, error) || error)
	{
		std::remove(temporary.c_str());
		return false;
	}
	std::string backup = path + ".bak";
	int backupNumber = 1;
	while (std::filesystem::exists(backup, error) && !error)
	{
		backup = path + ".bak" + std::to_string(backupNumber);
		++backupNumber;
	}
	if (error || std::rename(path.c_str(), backup.c_str()) != 0)
	{
		std::remove(temporary.c_str());
		return false;
	}
	if (std::rename(temporary.c_str(), path.c_str()) != 0)
	{
		std::rename(backup.c_str(), path.c_str());
		std::remove(temporary.c_str());
		return false;
	}
	std::remove(backup.c_str());
	return true;
}

bool SaveManager::readMode(const std::string& path, std::string& mode) const
{
	std::ifstream input(path);
	std::string magic, value;
	if (!(input >> magic >> value) || (magic != "ROBOTGAME3" && magic != "ROBOTGAME3D"))
	{
		return false;
	}
	if (value != "fixed" && value != "random" && value != "endless")
	{
		return false;
	}
	mode = value;
	return true;
}

bool SaveManager::load(const std::string& path, const std::string& expectedMode,
	int limit, int& number, bool& activeTurn, int& viewMode,
	std::list<Level>& levels, DifficultySettings& difficulty) const
{
	std::ifstream input(path);
	std::string header;
	if (!std::getline(input, header))
	{
		return false;
	}
	std::istringstream parser(header);
	std::string magic, mode, extra;
	int savedNumber, turn, savedView;
	int difficultyLevel = Constants::Difficulty::EASY;
	int modifiers = 0;
	if (!(parser >> magic >> mode >> savedNumber >> turn >> savedView) ||
		(magic != "ROBOTGAME3" && magic != "ROBOTGAME3D") || mode != expectedMode ||
		savedNumber < 1 || (limit > 0 && savedNumber > limit) ||
		(turn != 0 && turn != 1) ||
		savedView < 0 || savedView >= Constants::SaveManager::VIEW_MODES) return false;
	if (magic == "ROBOTGAME3D" && !(parser >> difficultyLevel >> modifiers))
	{
		return false;
	}
	if (parser >> extra)
	{
		return false;
	}
	DifficultySettings savedDifficulty;
	if (!savedDifficulty.restore(difficultyLevel, modifiers))
	{
		return false;
	}
	LevelData data;
	if (!data.load(input))
	{
		return false;
	}
	std::list<Level> candidate;
	candidate.emplace_back(data, false, savedDifficulty);
	if (!candidate.front().load(input, magic == "ROBOTGAME3D"))
	{
		return false;
	}
	input >> std::ws;
	if (input.peek() != std::char_traits<char>::eof())
	{
		return false;
	}
	if (!candidate.front().getPlayer().isAlive())
	{
		return false;
	}
	if (!turn && (candidate.front().getController().getMovementLeft() != 0 ||
		candidate.front().getController().hasUsedAbility())) return false;
	levels.swap(candidate);
	number = savedNumber;
	activeTurn = turn != 0;
	viewMode = savedView;
	difficulty = savedDifficulty;
	return true;
}

bool SaveManager::load(const std::string& path, const std::string& expectedMode,
	int limit, int& number, bool& activeTurn, int& viewMode,
	std::list<Level>& levels) const
{
	DifficultySettings difficulty;
	return load(path, expectedMode, limit, number, activeTurn, viewMode, levels, difficulty);
}