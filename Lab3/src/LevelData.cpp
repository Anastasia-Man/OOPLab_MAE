#include "LevelData.h"
#include "Constants.h"
#include <cstddef>
#include <set>
#include <istream>
#include <ostream>
#include <utility>

LevelData::LevelData()
	: width(Constants::LevelData::DEFAULT_FIELD_SIZE), height(Constants::LevelData::DEFAULT_FIELD_SIZE),
	  playerX(Constants::LevelData::DEFAULT_PLAYER_X), playerY(Constants::LevelData::DEFAULT_PLAYER_Y),
	  allyX(Constants::LevelData::DEFAULT_ALLY_X), allyY(Constants::LevelData::DEFAULT_ALLY_Y),
	  factoryX(Constants::LevelData::DEFAULT_FACTORY_X), factoryY(Constants::LevelData::DEFAULT_FACTORY_Y),
	  spawnInterval(Constants::LevelData::DEFAULT_SPAWN_INTERVAL),
	  enemyRank(Constants::LevelData::DEFAULT_ENEMY_RANK),
	  rows(Constants::LevelData::DEFAULT_FIELD_SIZE,
		std::string(Constants::LevelData::DEFAULT_FIELD_SIZE, '.')),
	  enemies({{Constants::LevelData::DEFAULT_ENEMY_X, Constants::LevelData::DEFAULT_ENEMY_Y}}) {}

bool LevelData::set(const LevelDataDraft& draft)
{
	LevelData candidate;
	candidate.width = draft.width;
	candidate.height = draft.height;
	candidate.playerX = draft.playerX;
	candidate.playerY = draft.playerY;
	candidate.allyX = draft.allyX;
	candidate.allyY = draft.allyY;
	candidate.factoryX = draft.factoryX;
	candidate.factoryY = draft.factoryY;
	candidate.spawnInterval = draft.spawnInterval;
	candidate.enemyRank = draft.enemyRank;
	candidate.rows = draft.rows;
	candidate.enemies = draft.enemies;
	candidate.statuses = draft.statuses;
	if (!candidate.isValid())
	{
		return false;
	}
	*this = std::move(candidate);
	return true;
}

bool LevelData::isValid() const
{
	if (width < Constants::LevelData::MIN_FIELD_SIZE || width > Constants::LevelData::MAX_FIELD_SIZE || height < Constants::LevelData::MIN_FIELD_SIZE || height > Constants::LevelData::MAX_FIELD_SIZE ||
		spawnInterval < 1 || spawnInterval > Constants::LevelData::MAX_SPAWN_INTERVAL ||
		enemyRank < 1 || enemyRank > Constants::SavedRobot::MAX_RANK ||
		rows.size() != static_cast<std::size_t>(height) || enemies.empty() || enemies.size() > Constants::LevelData::MAX_ENEMIES ||
		statuses.size() > static_cast<std::size_t>(width * height * Constants::LevelData::MAX_STATUSES_PER_CELL)) return false;
	for (const std::string& row : rows)
	{
		if (row.size() != static_cast<std::size_t>(width))
		{
			return false;
		}
		for (char cell : row)
			if (cell != '.' && cell != '#' && cell != '2' && cell != '3')
			{
				return false;
			}
	}
	if (factoryX < 0 || factoryY < 0 || factoryX + Constants::LevelData::FACTORY_SIZE > width || factoryY + Constants::LevelData::FACTORY_SIZE > height)
	{
		return false;
	}
	std::set<std::pair<int,int>> occupied;
	for (int y = factoryY; y < factoryY + Constants::LevelData::FACTORY_SIZE; ++y)
		for (int x = factoryX; x < factoryX + Constants::LevelData::FACTORY_SIZE; ++x)
		{
			if (rows.at(y).at(x) == '#')
			{
				return false;
			}
			occupied.insert({x, y});
		}
	std::vector<std::pair<int, int>> robots = {{playerX, playerY}, {allyX, allyY}};
	for (const auto& enemy : enemies) robots.push_back(enemy);
	for (const auto& place : robots)
	{
		int x = place.first, y = place.second;
		if (x < 0 || x >= width || y < 0 || y >= height || rows.at(y).at(x) == '#' ||
			!occupied.insert(place).second) return false;
	}
	std::vector<std::vector<int>> statusCount(height, std::vector<int>(width, 0));
	for (const auto& entry : statuses)
	{
		int x = std::get<0>(entry), y = std::get<1>(entry), type = std::get<2>(entry);
		if (x < 0 || x >= width || y < 0 || y >= height || type < 0 || type >= Constants::GameField::STATUS_TYPES ||
			rows.at(y).at(x) == '#' || occupied.count({x,y}) != 0 || ++statusCount.at(y).at(x) > Constants::LevelData::MAX_STATUSES_PER_CELL) return false;
	}
	return true;
}

void LevelData::save(std::ostream& output) const
{
	output << width << ' ' << height << '\n';
	output << playerX << ' ' << playerY << ' ' << allyX << ' ' << allyY << '\n';
	output << factoryX << ' ' << factoryY << ' ' << spawnInterval << ' ' << enemyRank << '\n';
	for (const std::string& row : rows) output << row << '\n';
	output << enemies.size() << '\n';
	for (const auto& point : enemies) output << point.first << ' ' << point.second << '\n';
	output << statuses.size() << '\n';
	for (const auto& status : statuses)
		output << std::get<0>(status) << ' ' << std::get<1>(status) << ' ' << std::get<2>(status) << '\n';
}

bool LevelData::load(std::istream& input)
{
	LevelDataDraft draft;
	if (!(input >> draft.width >> draft.height) ||
		draft.width < Constants::LevelData::MIN_FIELD_SIZE ||
		draft.width > Constants::LevelData::MAX_FIELD_SIZE ||
		draft.height < Constants::LevelData::MIN_FIELD_SIZE ||
		draft.height > Constants::LevelData::MAX_FIELD_SIZE) return false;
	if (!(input >> draft.playerX >> draft.playerY >> draft.allyX >> draft.allyY))
	{
		return false;
	}
	if (!(input >> draft.factoryX >> draft.factoryY >> draft.spawnInterval >> draft.enemyRank))
	{
		return false;
	}
	for (int y = 0; y < draft.height; ++y)
	{
		std::string row;
		if (!(input >> row))
		{
			return false;
		}
		draft.rows.push_back(row);
	}
	int enemyCount;
	if (!(input >> enemyCount) || enemyCount < 1 || enemyCount > Constants::LevelData::MAX_ENEMIES)
	{
		return false;
	}
	for (int i = 0; i < enemyCount; ++i)
	{
		int x, y;
		if (!(input >> x >> y))
		{
			return false;
		}
		draft.enemies.push_back({x, y});
	}
	int statusCount;
	if (!(input >> statusCount) || statusCount < 0 ||
		statusCount > draft.width * draft.height * Constants::LevelData::MAX_STATUSES_PER_CELL) return false;
	for (int i = 0; i < statusCount; ++i)
	{
		int x, y, type;
		if (!(input >> x >> y >> type))
		{
			return false;
		}
		draft.statuses.push_back({x, y, type});
	}
	return set(draft);
}

int LevelData::getWidth() const { return width; }
int LevelData::getHeight() const { return height; }
int LevelData::getPlayerX() const { return playerX; }
int LevelData::getPlayerY() const { return playerY; }
int LevelData::getAllyX() const { return allyX; }
int LevelData::getAllyY() const { return allyY; }
int LevelData::getFactoryX() const { return factoryX; }
int LevelData::getFactoryY() const { return factoryY; }
int LevelData::getSpawnInterval() const { return spawnInterval; }
int LevelData::getEnemyRank() const { return enemyRank; }
const std::vector<std::string>& LevelData::getRows() const { return rows; }
const std::vector<std::pair<int, int>>& LevelData::getEnemies() const { return enemies; }
const std::vector<std::tuple<int, int, int>>& LevelData::getStatuses() const { return statuses; }