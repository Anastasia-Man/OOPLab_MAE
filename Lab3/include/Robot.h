#ifndef ROBOT_H
#define ROBOT_H

#include "IAbility.h"
#include "Slowdown.h"
#include "Overload.h"
#include "Burning.h"
#include "Shield.h"
#include <vector>
#include <cstddef>
#include <iosfwd>

enum class RobotTeam
{
	Player,
	Enemy
};

class Robot
{
private:
	int health;
	int maxHealth;
	int attack;
	int speed;
	int energy;
	int maxEnergy;
	int experience;
	int experienceToNextRank;
	int rank;
	int upgradePoints;
	RobotTeam team;
	std::vector<IAbility*> abilities;
	Slowdown slowdown;
	Overload overload;
	Burning burning;
	Shield shield;

	void rankUp();

public:
	Robot(int maxHealth, int attack, int speed, int maxEnergy,
		int experienceToNextRank, RobotTeam team);

	void takeDamage(int damage);
	void heal(int amount);
	void spendEnergy(int amount);
	void restoreEnergy(int amount);
	void addExperience(int amount);
	void interact(Robot& other);

	void addAbility(IAbility* ability);
	bool hasAbility(const IAbility* ability) const;
	bool useAbility(std::size_t index, GameField& field, int x, int y);
	std::size_t getAbilityCount() const;
	const IAbility* getAbility(std::size_t index) const;

	void addStatus(StatusType status);
	void addShield(int amount);
	void endTurn();
	bool canMove() const;
	std::vector<const IStatus*> getActiveStatuses() const;
	int getUpgradePoints() const;
	void useUpgradePoint();

	void copyProgress(const Robot& source, bool keepStatuses = false);
	void promoteToRank(int targetRank);
	void save(std::ostream& output) const;
	bool load(std::istream& input);
	void clearAbilities();
	int getHealth() const;
	int getMaxHealth() const;
	int getAttack() const;
	int getSpeed() const;
	int getEnergy() const;
	int getMaxEnergy() const;
	int getExperience() const;
	int getExperienceToNextRank() const;
	int getRank() const;
	RobotTeam getTeam() const;
	bool isAlive() const;
};

#endif