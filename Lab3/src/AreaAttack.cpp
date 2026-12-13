#include "Constants.h"
#include "AreaAttack.h"
#include "Robot.h"
#include "GameField.h"
#include <cstdlib>

AreaAttack::AreaAttack()
{
	radius = Constants::AreaAttack::INITIAL_RADIUS;
}

bool AreaAttack::use(Robot& robot, GameField& field, int, int)
{
	if (!robot.isAlive() || robot.getEnergy() < Constants::AreaAttack::ENERGY_COST)
	{
		return false;
	}
	RobotPosition* robotPosition = field.getRobotPosition(&robot);
	if (robotPosition == nullptr)
	{
		return false;
	}

	robot.spendEnergy(Constants::AreaAttack::ENERGY_COST);
	for (const RobotPosition& position : field.getRobotPositions())
	{
		Robot* target = position.getRobot();
		if (target == nullptr || target == &robot || !target->isAlive())
		{
			continue;
		}

		int dx = std::abs(position.getX() - robotPosition->getX());
		int dy = std::abs(position.getY() - robotPosition->getY());
		if (dx <= radius && dy <= radius)
		{
			target->takeDamage(robot.getAttack());
			if (target->isAlive())
			{
				target->addStatus(StatusType::Overload);
			}
		}
	}
	field.removeDeadRobots();
	return true;
}

void AreaAttack::upgrade()
{
	radius += Constants::AreaAttack::RADIUS_INCREASE;
}

int AreaAttack::getEnergyCost() const
{
	return Constants::AreaAttack::ENERGY_COST;
}

const char* AreaAttack::getName() const
{
	return "Area Attack";
}

bool AreaAttack::requiresTarget() const
{
	return false;
}