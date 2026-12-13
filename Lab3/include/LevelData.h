#ifndef LEVEL_DATA_H
#define LEVEL_DATA_H

#include "LevelDataDraft.h"
#include <iosfwd>

class LevelData
{
private:
	int width;
	int height;
	int playerX;
	int playerY;
	int allyX;
	int allyY;
	int factoryX;
	int factoryY;
	int spawnInterval;
	int enemyRank;
	std::vector<std::string> rows;
	std::vector<std::pair<int, int>> enemies;
	std::vector<std::tuple<int, int, int>> statuses;

public:
	LevelData();
	bool set(const LevelDataDraft& draft);
	bool isValid() const;
	void save(std::ostream& output) const;
	bool load(std::istream& input);
	int getWidth() const;
	int getHeight() const;
	int getPlayerX() const;
	int getPlayerY() const;
	int getAllyX() const;
	int getAllyY() const;
	int getFactoryX() const;
	int getFactoryY() const;
	int getSpawnInterval() const;
	int getEnemyRank() const;
	const std::vector<std::string>& getRows() const;
	const std::vector<std::pair<int, int>>& getEnemies() const;
	const std::vector<std::tuple<int, int, int>>& getStatuses() const;
};

#endif