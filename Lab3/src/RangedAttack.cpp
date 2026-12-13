#include "Constants.h"
#include "RangedAttack.h"
#include "Robot.h"
#include "GameField.h"
#include <cstdlib>

RangedAttack::RangedAttack()
{
	damage = Constants::RangedAttack::INITIAL_DAMAGE;
}

bool RangedAttack::use(Robot& robot, GameField& field, int x, int y)
{
	if (!robot.isAlive() || robot.getEnergy() < Constants::RangedAttack::ENERGY_COST)
	{
		return false;
	}

	RobotPosition* position = field.getRobotPosition(&robot);
	Robot* target = field.getRobotAt(x, y);
	if (position == nullptr || target == nullptr || target == &robot || !target->isAlive())
		return false;

	int dx = std::abs(position->getX() - x);
	int dy = std::abs(position->getY() - y);
	if (dx > Constants::RangedAttack::ATTACK_RADIUS || dy > Constants::RangedAttack::ATTACK_RADIUS)
	{
		return false;
	}

	robot.spendEnergy(Constants::RangedAttack::ENERGY_COST);
	target->takeDamage(damage);
	if (target->isAlive())
	{
		target->addStatus(StatusType::Burning);
	}
	field.removeDeadRobots();
	return true;
}

void RangedAttack::upgrade()
{
	damage += Constants::RangedAttack::DAMAGE_INCREASE;
}

int RangedAttack::getEnergyCost() const
{
	return Constants::RangedAttack::ENERGY_COST;
}

const char* RangedAttack::getName() const
{
	return "Ranged Attack";
}

bool RangedAttack::requiresTarget() const
{
	return true;
}