#ifndef FACTORY_CONTROLLER_H
#define FACTORY_CONTROLLER_H

#include "AbilityCollection.h"
#include "GameField.h"
#include "RobotFactory.h"
#include <list>

class FactoryController
{
private:
	GameField& field;
	RobotFactory& factory;
	std::list<Robot>& enemies;
	AbilityCollection& abilities;

public:
	FactoryController(GameField& field, RobotFactory& factory,
		std::list<Robot>& enemies, AbilityCollection& abilities);
	void placeFactory();
	void spawnEnemy();
};

#endif