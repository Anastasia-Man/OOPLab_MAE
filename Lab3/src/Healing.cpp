#include "Constants.h"
#include "Healing.h"
#include "Robot.h"

Healing::Healing()
{
	healing = Constants::Healing::INITIAL_HEALING;
}

bool Healing::use(Robot& robot, GameField&, int, int)
{
	if (!robot.isAlive() || robot.getEnergy() < Constants::Healing::ENERGY_COST)
	{
		return false;
	}
	int missingHealth = robot.getMaxHealth() - robot.getHealth();
	int shieldAmount = healing > missingHealth ? healing - missingHealth : 0;

	robot.spendEnergy(Constants::Healing::ENERGY_COST);
	robot.heal(healing);
	if (shieldAmount > 0)
	{
		robot.addShield(shieldAmount);
	}
	return true;
}

void Healing::upgrade()
{
	healing += Constants::Healing::HEALING_INCREASE;
}

int Healing::getEnergyCost() const
{
	return Constants::Healing::ENERGY_COST;
}

const char* Healing::getName() const
{
	return "Healing";
}

bool Healing::requiresTarget() const
{
	return false;
}