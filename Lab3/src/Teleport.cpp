#include "Constants.h"
#include "Teleport.h"
#include "Robot.h"
#include "GameField.h"
#include <cstdlib>

Teleport::Teleport() : energyCost(Constants::Teleport::INITIAL_ENERGY_COST) {}

bool Teleport::use(Robot& robot, GameField& field, int x, int y)
{
	if (!robot.canMove() || robot.getEnergy() < energyCost)
	{
		return false;
	}
	if (x < 0 || x >= field.getWidth() || y < 0 || y >= field.getHeight())
	{
		return false;
	}

	RobotPosition* position = field.getRobotPosition(&robot);
	if (position == nullptr)
	{
		return false;
	}

	int dx = std::abs(position->getX() - x);
	int dy = std::abs(position->getY() - y);
	if (dx > Constants::Teleport::TELEPORT_RADIUS || dy > Constants::Teleport::TELEPORT_RADIUS)
	{
		return false;
	}
	if (!field.teleportRobot(&robot, x, y))
	{
		return false;
	}

	robot.spendEnergy(energyCost);
	return true;
}

void Teleport::upgrade()
{
	if (energyCost > Constants::Teleport::MIN_ENERGY_COST)
	{
		energyCost -= Constants::Teleport::ENERGY_COST_REDUCTION;
		if (energyCost < Constants::Teleport::MIN_ENERGY_COST)
		{
			energyCost = Constants::Teleport::MIN_ENERGY_COST;
		}
	}
}

int Teleport::getEnergyCost() const { return energyCost; }
const char* Teleport::getName() const { return "Teleport"; }
bool Teleport::requiresTarget() const { return true; }