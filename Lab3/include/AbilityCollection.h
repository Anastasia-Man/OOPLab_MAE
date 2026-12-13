#ifndef ABILITY_COLLECTION_H
#define ABILITY_COLLECTION_H

#include "AreaAttack.h"
#include "RangedAttack.h"
#include "Healing.h"
#include "Teleport.h"
#include "Constants.h"
#include <array>
#include <list>
#include <random>

class Robot;

class AbilityCollection
{
private:
	AreaAttack areaAttack;
	RangedAttack rangedAttack;
	Healing healing;
	Teleport teleport;
	std::list<Healing> enemyHealing;
	std::list<Teleport> enemyTeleport;
	std::mt19937 generator;
	std::array<int, Constants::AbilityCollection::PLAYER_ABILITY_COUNT> upgrades;

public:
	AbilityCollection();
	IAbility* getPlayerAbility(int index);
	const IAbility* getPlayerAbility(int index) const;
	int getPlayerAbilityIndex(const IAbility* ability) const;
	int getEnemyAbilityType(const Robot& robot) const;
	bool assignEnemyAbility(Robot& robot, int type);
	bool upgradeAbility(int index);
	int getUpgradeCount(int index) const;
	bool restoreUpgrades(int index, int count);
	void copyUpgrades(const AbilityCollection& source);
	void assignEnemyAbility(Robot& robot);
};

#endif