#include "RandomLevelGenerator.h"
#include "Constants.h"
#include <algorithm>
#include <utility>

RandomLevelGenerator::RandomLevelGenerator() : generator(std::random_device{}()) {}
const char* RandomLevelGenerator::getMode() const { return "random"; }

bool RandomLevelGenerator::generate(int number, LevelData& data)
{
	if (number < 1)
	{
		return false;
	}
	LevelDataDraft next;
	next.width = std::min(Constants::RandomLevel::START_SIZE + number / Constants::RandomLevel::FIELD_GROW_INTERVAL, Constants::RandomLevel::MAX_FIELD_SIZE);
	next.height = std::min(Constants::RandomLevel::START_SIZE + number / Constants::RandomLevel::FIELD_GROW_INTERVAL, Constants::RandomLevel::MAX_FIELD_SIZE);
	next.playerX = Constants::LevelData::DEFAULT_PLAYER_X;
	next.playerY = Constants::LevelData::DEFAULT_PLAYER_Y;
	next.allyX = Constants::LevelData::DEFAULT_ALLY_X;
	next.allyY = Constants::LevelData::DEFAULT_ALLY_Y;
	next.factoryX = next.width - Constants::RandomLevel::FACTORY_RIGHT_MARGIN;
	next.factoryY = Constants::LevelData::DEFAULT_FACTORY_Y;
	next.spawnInterval = std::max(Constants::RandomLevel::MIN_SPAWN_INTERVAL, Constants::RandomLevel::INITIAL_SPAWN_INTERVAL - number / Constants::RandomLevel::DIFFICULTY_INTERVAL);
	next.enemyRank = std::min(number, Constants::SavedRobot::MAX_RANK);
	next.rows.assign(next.height, std::string(next.width, '.'));
	std::uniform_int_distribution<int> chance(0, Constants::RandomLevel::PERCENT_MAX);
	for (int y = 1; y < next.height - 1; ++y)
		for (int x = 1; x < next.width - 1; ++x)
		{
			if ((x <= Constants::RandomLevel::SAFE_START_RADIUS && y <= Constants::RandomLevel::SAFE_START_RADIUS) ||
				(x == next.playerX && y == next.playerY) ||
				(x == next.allyX && y == next.allyY) ||
				(x >= next.factoryX - 1 && x <= next.factoryX + 2 &&
				 y >= next.factoryY - 1 && y <= next.factoryY + 2)) continue;
			int dice = chance(generator);
			if (dice < std::min(Constants::RandomLevel::BASE_OBSTACLE_CHANCE + number / Constants::RandomLevel::DIFFICULTY_INTERVAL, Constants::RandomLevel::MAX_OBSTACLE_CHANCE))
			{
				next.rows.at(y).at(x) = '#';
			}
			else if (dice < Constants::RandomLevel::MEDIUM_COST_CHANCE)
			{
				next.rows.at(y).at(x) = '2';
			}
			else if (dice < Constants::RandomLevel::HIGH_COST_CHANCE)
			{
				next.rows.at(y).at(x) = '3';
			}
		}
	int count = std::min(number, Constants::RandomLevel::MAX_INITIAL_ENEMIES - 1) + 1;
	for (int y = next.height - 2; y >= 1 && static_cast<int>(next.enemies.size()) < count; --y)
		for (int x = next.width - 2; x >= next.width / 2 && static_cast<int>(next.enemies.size()) < count; --x)
		{
			if (next.rows.at(y).at(x) != '.')
			{
				continue;
			}
			if (x >= next.factoryX && x < next.factoryX + 2 &&
				y >= next.factoryY && y < next.factoryY + 2) continue;
			next.enemies.push_back({x,y});
		}
	for (int y = 0; y < next.height; ++y)
		for (int x = 0; x < next.width; ++x)
		{
			if (next.rows.at(y).at(x) == '#')
			{
				continue;
			}
			if ((x <= Constants::RandomLevel::SAFE_START_RADIUS && y <= Constants::RandomLevel::SAFE_START_RADIUS) ||
				(x == next.playerX && y == next.playerY) ||
				(x == next.allyX && y == next.allyY) ||
				(x >= next.factoryX && x < next.factoryX + 2 &&
				 y >= next.factoryY && y < next.factoryY + 2)) continue;
			bool occupied = false;
			for (const auto& enemy : next.enemies)
				if (enemy.first == x && enemy.second == y)
				{
					occupied = true;
				}
			if (occupied)
			{
				continue;
			}
			int value = chance(generator);
			int amount = value < Constants::RandomLevel::BASE_ONE_STATUS_CHANCE + std::min(number, Constants::RandomLevel::STATUS_RANK_LIMIT) * Constants::RandomLevel::STATUS_GROWTH ? 1 : 0;
			if (value < std::min(Constants::RandomLevel::BASE_TWO_STATUS_CHANCE + number / Constants::RandomLevel::DIFFICULTY_INTERVAL, Constants::RandomLevel::MAX_TWO_STATUS_CHANCE))
			{
				amount = 2;
			}
			for (int i = 0; i < amount; ++i)
			{
				std::uniform_int_distribution<int> statusType(0, Constants::Difficulty::STATUS_TYPES - 1);
				next.statuses.push_back({x,y,statusType(generator)});
			}
		}
	return data.set(next);
}