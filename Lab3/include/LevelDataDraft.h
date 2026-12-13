#ifndef LEVEL_DATA_DRAFT_H
#define LEVEL_DATA_DRAFT_H

#include "Constants.h"

#include <string>
#include <tuple>
#include <utility>
#include <vector>

struct LevelDataDraft
{
	int width = Constants::LevelData::DEFAULT_FIELD_SIZE;
	int height = Constants::LevelData::DEFAULT_FIELD_SIZE;
	int playerX = Constants::LevelData::DEFAULT_PLAYER_X;
	int playerY = Constants::LevelData::DEFAULT_PLAYER_Y;
	int allyX = Constants::LevelData::DEFAULT_ALLY_X;
	int allyY = Constants::LevelData::DEFAULT_ALLY_Y;
	int factoryX = Constants::LevelData::DEFAULT_FACTORY_X;
	int factoryY = Constants::LevelData::DEFAULT_FACTORY_Y;
	int spawnInterval = Constants::LevelData::DEFAULT_SPAWN_INTERVAL;
	int enemyRank = Constants::LevelData::DEFAULT_ENEMY_RANK;
	std::vector<std::string> rows;
	std::vector<std::pair<int, int>> enemies;
	std::vector<std::tuple<int, int, int>> statuses;
};

#endif