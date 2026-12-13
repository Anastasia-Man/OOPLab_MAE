#ifndef ROBOT_FACTORY_H
#define ROBOT_FACTORY_H

#include "Robot.h"

class RobotFactory
{
private:
	int x;
	int y;
	int spawnInterval;
	int turnsUntilSpawn;
	int enemyRank;

public:
	RobotFactory(int x, int y, int spawnInterval, int enemyRank = 1);
	int getX() const;
	int getY() const;
	bool occupiesCell(int cellX, int cellY) const;
	bool updateSpawnTimer();
	int getSpawnInterval() const;
	int getTurnsUntilSpawn() const;
	bool restoreTimer(int turns);
	Robot createEnemy() const;
};

#endif