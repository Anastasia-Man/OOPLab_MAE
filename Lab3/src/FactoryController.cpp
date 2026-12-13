#include "Constants.h"
#include "FactoryController.h"

FactoryController::FactoryController(GameField& gameField, RobotFactory& robotFactory,
	std::list<Robot>& enemyRobots, AbilityCollection& abilityCollection)
	: field(gameField), factory(robotFactory), enemies(enemyRobots), abilities(abilityCollection) {}

void FactoryController::placeFactory()
{
	for (int y = factory.getY(); y < factory.getY() + Constants::RobotFactory::SIZE; ++y)
	{
		for (int x = factory.getX(); x < factory.getX() + Constants::RobotFactory::SIZE; ++x)
			field.setCellWalkable(x, y, false);
	}
}

void FactoryController::spawnEnemy()
{
	if (!factory.updateSpawnTimer())
	{
		return;
	}
	int minX = factory.getX() - Constants::FactoryController::SPAWN_MARGIN;
	int minY = factory.getY() - Constants::FactoryController::SPAWN_MARGIN;
	int maxX = factory.getX() + Constants::RobotFactory::SIZE;
	int maxY = factory.getY() + Constants::RobotFactory::SIZE;

	for (int y = minY; y <= maxY; ++y)
	{
		for (int x = minX; x <= maxX; ++x)
		{
			if (factory.occupiesCell(x, y) || !field.isFreeCell(x, y))
			{
				continue;
			}
			enemies.push_back(factory.createEnemy());
			Robot* enemy = &enemies.back();
			if (!field.addRobot(enemy, x, y))
			{
				enemies.pop_back();
				continue;
			}
			abilities.assignEnemyAbility(*enemy);
			return;
		}
	}
}