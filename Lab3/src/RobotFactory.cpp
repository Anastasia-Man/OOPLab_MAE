#include "Constants.h"
#include "RobotFactory.h"

RobotFactory::RobotFactory(int factoryX, int factoryY, int initialSpawnInterval, int initialEnemyRank)
{
	if (factoryX < 0)
	{
		factoryX = 0;
	}
	if (factoryY < 0)
	{
		factoryY = 0;
	}
	if (initialSpawnInterval < Constants::RobotFactory::MIN_SPAWN_INTERVAL)
		initialSpawnInterval = Constants::RobotFactory::MIN_SPAWN_INTERVAL;

	x = factoryX;
	y = factoryY;
	spawnInterval = initialSpawnInterval;
	turnsUntilSpawn = initialSpawnInterval;
	enemyRank = initialEnemyRank > 0 ? initialEnemyRank : 1;
}

int RobotFactory::getX() const { return x; }
int RobotFactory::getY() const { return y; }

bool RobotFactory::occupiesCell(int cellX, int cellY) const
{
	return cellX >= x && cellX < x + Constants::RobotFactory::SIZE && cellY >= y && cellY < y + Constants::RobotFactory::SIZE;
}

bool RobotFactory::updateSpawnTimer()
{
	--turnsUntilSpawn;
	if (turnsUntilSpawn > 0)
	{
		return false;
	}
	turnsUntilSpawn = spawnInterval;
	return true;
}

Robot RobotFactory::createEnemy() const
{
	Robot enemy(Constants::RobotFactory::ENEMY_HEALTH, Constants::RobotFactory::ENEMY_ATTACK, Constants::RobotFactory::ENEMY_SPEED, Constants::RobotFactory::ENEMY_ENERGY,
		Constants::RobotFactory::ENEMY_EXPERIENCE_THRESHOLD, RobotTeam::Enemy);
	enemy.promoteToRank(enemyRank);
	return enemy;
}

int RobotFactory::getSpawnInterval() const { return spawnInterval; }
int RobotFactory::getTurnsUntilSpawn() const { return turnsUntilSpawn; }
bool RobotFactory::restoreTimer(int turns)
{
	if (turns < 1 || turns > spawnInterval)
	{
		return false;
	}
	turnsUntilSpawn = turns;
	return true;
}