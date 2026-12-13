#include "Constants.h"
#include "AbilityCollection.h"
#include "Robot.h"

AbilityCollection::AbilityCollection() : generator(std::random_device{}()), upgrades{0, 0, 0, 0} {}

IAbility* AbilityCollection::getPlayerAbility(int index)
{
	switch (index)
	{
	case Constants::AbilityCollection::PLAYER_AREA_ATTACK: return &areaAttack;
	case Constants::AbilityCollection::PLAYER_RANGED_ATTACK: return &rangedAttack;
	case Constants::AbilityCollection::PLAYER_HEALING: return &healing;
	case Constants::AbilityCollection::PLAYER_TELEPORT: return &teleport;
	default: return nullptr;
	}
}

void AbilityCollection::assignEnemyAbility(Robot& robot)
{
	std::uniform_int_distribution<int> choice(Constants::AbilityCollection::HEAL_CHOICE, Constants::AbilityCollection::TELEPORT_CHOICE);
	if (choice(generator) == Constants::AbilityCollection::HEAL_CHOICE)
	{
		enemyHealing.emplace_back();
		robot.addAbility(&enemyHealing.back());
	}
	else
	{
		enemyTeleport.emplace_back();
		robot.addAbility(&enemyTeleport.back());
	}
}

int AbilityCollection::getPlayerAbilityIndex(const IAbility* ability) const
{
	if (ability == &areaAttack)
	{
		return Constants::AbilityCollection::PLAYER_AREA_ATTACK;
	}
	if (ability == &rangedAttack)
	{
		return Constants::AbilityCollection::PLAYER_RANGED_ATTACK;
	}
	if (ability == &healing)
	{
		return Constants::AbilityCollection::PLAYER_HEALING;
	}
	if (ability == &teleport)
	{
		return Constants::AbilityCollection::PLAYER_TELEPORT;
	}
	return -1;
}

int AbilityCollection::getEnemyAbilityType(const Robot& robot) const
{
	const IAbility* ability = robot.getAbility(0);
	if (dynamic_cast<const Healing*>(ability) != nullptr)
	{
		return Constants::AbilityCollection::HEAL_CHOICE;
	}
	if (dynamic_cast<const Teleport*>(ability) != nullptr)
	{
		return Constants::AbilityCollection::TELEPORT_CHOICE;
	}
	return -1;
}

bool AbilityCollection::assignEnemyAbility(Robot& robot, int type)
{
	if (type == Constants::AbilityCollection::HEAL_CHOICE)
	{
		enemyHealing.emplace_back();
		robot.addAbility(&enemyHealing.back());
		return true;
	}
	if (type == Constants::AbilityCollection::TELEPORT_CHOICE)
	{
		enemyTeleport.emplace_back();
		robot.addAbility(&enemyTeleport.back());
		return true;
	}
	return false;
}

bool AbilityCollection::upgradeAbility(int index)
{
	if (index < 0 || index >= Constants::AbilityCollection::PLAYER_ABILITY_COUNT || upgrades.at(index) >= Constants::AbilityCollection::MAX_UPGRADES)
	{
		return false;
	}
	getPlayerAbility(index)->upgrade();
	++upgrades.at(index);
	return true;
}

int AbilityCollection::getUpgradeCount(int index) const
{
	if (index < 0 || index >= Constants::AbilityCollection::PLAYER_ABILITY_COUNT)
	{
		return -1;
	}
	return upgrades.at(index);
}

bool AbilityCollection::restoreUpgrades(int index, int count)
{
	if (index < 0 || index >= Constants::AbilityCollection::PLAYER_ABILITY_COUNT || count < 0 || count > Constants::AbilityCollection::MAX_UPGRADES || upgrades.at(index) != 0)
		return false;
	for (int i = 0; i < count; ++i) upgradeAbility(index);
	return true;
}

void AbilityCollection::copyUpgrades(const AbilityCollection& source)
{
	for (int i = 0; i < Constants::AbilityCollection::PLAYER_ABILITY_COUNT; ++i)
		restoreUpgrades(i, source.getUpgradeCount(i));
}

const IAbility* AbilityCollection::getPlayerAbility(int index) const
{
	switch (index)
	{
	case Constants::AbilityCollection::PLAYER_AREA_ATTACK: return &areaAttack;
	case Constants::AbilityCollection::PLAYER_RANGED_ATTACK: return &rangedAttack;
	case Constants::AbilityCollection::PLAYER_HEALING: return &healing;
	case Constants::AbilityCollection::PLAYER_TELEPORT: return &teleport;
	default: return nullptr;
	}
}