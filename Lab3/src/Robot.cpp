#include "Constants.h"
#include "Robot.h"
#include <istream>
#include <ostream>

Robot::Robot(int initialHealth, int initialAttack, int initialSpeed, int initialEnergy,
	int rankExperience, RobotTeam robotTeam)
{
	if (initialHealth < Constants::Robot::MIN_HEALTH)
	{
		initialHealth = Constants::Robot::MIN_HEALTH;
	}
	if (initialAttack < 0)
	{
		initialAttack = 0;
	}
	if (initialSpeed < Constants::Robot::MIN_SPEED)
	{
		initialSpeed = Constants::Robot::MIN_SPEED;
	}
	if (initialEnergy < Constants::Robot::MIN_ENERGY)
	{
		initialEnergy = Constants::Robot::MIN_ENERGY;
	}
	if (rankExperience < Constants::Robot::MIN_EXPERIENCE_TO_RANK)
		rankExperience = Constants::Robot::MIN_EXPERIENCE_TO_RANK;

	maxHealth = initialHealth;
	health = initialHealth;
	attack = initialAttack;
	speed = initialSpeed;
	maxEnergy = initialEnergy;
	energy = initialEnergy;
	experience = 0;
	experienceToNextRank = rankExperience;
	rank = Constants::Robot::START_RANK;
	upgradePoints = 0;
	team = robotTeam;
}

void Robot::takeDamage(int damage)
{
	if (damage <= 0 || !isAlive()) return;
	IStatus* defense = &shield;
	damage = defense->absorbDamage(damage);
	if (damage >= health)
	{
		health = 0;
	}
	else health -= damage;
}

void Robot::heal(int amount)
{
	if (amount <= 0 || !isAlive()) return;
	if (amount >= maxHealth - health)
	{
		health = maxHealth;
	}
	else health += amount;
}

void Robot::spendEnergy(int amount)
{
	if (amount <= 0 || amount > energy) return;
	energy -= amount;
}

void Robot::restoreEnergy(int amount)
{
	if (amount <= 0 || !isAlive()) return;
	if (amount >= maxEnergy - energy)
	{
		energy = maxEnergy;
	}
	else energy += amount;
}

void Robot::addExperience(int amount)
{
	if (amount <= 0 || !isAlive()) return;
	while (amount > 0)
	{
		int needed = experienceToNextRank - experience;
		if (amount < needed)
		{
			experience += amount;
			return;
		}
		experience = 0;
		amount -= needed;
		rankUp();
	}
}

void Robot::rankUp()
{
	++rank;
	maxHealth += Constants::Robot::RANK_HEALTH_BONUS;
	attack += Constants::Robot::RANK_ATTACK_BONUS;
	maxEnergy += Constants::Robot::RANK_ENERGY_BONUS;
	health = maxHealth;
	energy = maxEnergy;
	if (team == RobotTeam::Player) ++upgradePoints;
}

void Robot::interact(Robot& other)
{
	if (!isAlive() || !other.isAlive() || this == &other) return;
	if (team == other.team)
	{
		if (other.health == other.maxHealth || energy < Constants::Robot::HEAL_ENERGY_COST) return;
		spendEnergy(Constants::Robot::HEAL_ENERGY_COST);
		other.heal(attack);
	}
	else
	{
		if (energy < Constants::Robot::ATTACK_ENERGY_COST) return;
		spendEnergy(Constants::Robot::ATTACK_ENERGY_COST);
		other.takeDamage(attack);
	}
}

void Robot::addAbility(IAbility* ability)
{
	if (ability == nullptr || hasAbility(ability)) return;
	abilities.push_back(ability);
}

bool Robot::hasAbility(const IAbility* ability) const
{
	for (const IAbility* current : abilities)
	{
		if (current == ability) return true;
	}
	return false;
}

bool Robot::useAbility(std::size_t index, GameField& field, int x, int y)
{
	if (!isAlive() || index >= abilities.size()) return false;
	IStatus* status = &overload;
	if (status->consumeAbilityBlock()) return false;
	return abilities.at(index)->use(*this, field, x, y);
}

std::size_t Robot::getAbilityCount() const { return abilities.size(); }

const IAbility* Robot::getAbility(std::size_t index) const
{
	if (index >= abilities.size()) return nullptr;
	return abilities.at(index);
}

void Robot::addStatus(StatusType status)
{
	if (!isAlive()) return;
	switch (status)
	{
	case StatusType::Slowdown: slowdown.apply(Constants::Robot::STATUS_APPLICATION_AMOUNT); break;
	case StatusType::Overload: overload.apply(Constants::Robot::STATUS_APPLICATION_AMOUNT); break;
	case StatusType::Burning: burning.apply(Constants::Robot::STATUS_APPLICATION_AMOUNT); break;
	case StatusType::Shield: shield.apply(Constants::Robot::DEFAULT_SHIELD); break;
	}
}

void Robot::addShield(int amount)
{
	if (isAlive() && amount > 0) shield.apply(amount);
}

void Robot::endTurn()
{
	slowdown.endTurn(*this);
	overload.endTurn(*this);
	burning.endTurn(*this);
	shield.endTurn(*this);
}

bool Robot::canMove() const
{
	const IStatus* status = &slowdown;
	return isAlive() && !status->blocksMovement();
}

std::vector<const IStatus*> Robot::getActiveStatuses() const
{
	std::vector<const IStatus*> active;
	const IStatus* statuses[] = { &slowdown, &overload, &burning, &shield };
	for (const IStatus* status : statuses)
	{
		if (status->isActive()) active.push_back(status);
	}
	return active;
}

int Robot::getUpgradePoints() const { return upgradePoints; }
void Robot::useUpgradePoint()
{
	if (upgradePoints > 0)
		--upgradePoints;
}
int Robot::getHealth() const { return health; }
int Robot::getMaxHealth() const { return maxHealth; }
int Robot::getAttack() const { return attack; }
int Robot::getSpeed() const { return speed; }
int Robot::getEnergy() const { return energy; }
int Robot::getMaxEnergy() const { return maxEnergy; }
int Robot::getExperience() const { return experience; }
int Robot::getExperienceToNextRank() const { return experienceToNextRank; }
int Robot::getRank() const { return rank; }
RobotTeam Robot::getTeam() const { return team; }
bool Robot::isAlive() const { return health > 0; }

void Robot::copyProgress(const Robot& source, bool keepStatuses)
{
	maxHealth = source.maxHealth;
	health = source.health;
	attack = source.attack;
	speed = source.speed;
	maxEnergy = source.maxEnergy;
	energy = maxEnergy;
	experience = source.experience;
	experienceToNextRank = source.experienceToNextRank;
	rank = source.rank;
	upgradePoints = source.upgradePoints;
	abilities.clear();
	if (keepStatuses)
	{
		slowdown = source.slowdown;
		overload = source.overload;
		burning = source.burning;
		shield = source.shield;
	}
	else
	{
		slowdown = Slowdown();
		overload = Overload();
		burning = Burning();
		shield = Shield();
	}
}

void Robot::promoteToRank(int targetRank)
{
	if (targetRank < 1 || targetRank > Constants::SavedRobot::MAX_RANK || team != RobotTeam::Enemy) return;
	while (rank < targetRank) addExperience(experienceToNextRank);
}

void Robot::save(std::ostream& output) const
{
	output << health << ' ' << maxHealth << ' ' << attack << ' ' << speed << ' '
		<< energy << ' ' << maxEnergy << ' ' << experience << ' '
		<< experienceToNextRank << ' ' << rank << ' ' << upgradePoints << ' '
		<< slowdown.getRemainingTurns() << ' ' << slowdown.getNewlyAppliedTurns() << ' '
		<< overload.getAmount() << ' ' << burning.getAmount() << ' '
		<< shield.getAmount() << '\n';
}

bool Robot::load(std::istream& input)
{
	int hp, maximumHp, strength, movement, stamina, maximumStamina;
	int xp, xpThreshold, currentRank, points, slow, newSlow, overloaded, burningTurns, protection;
	if (!(input >> hp >> maximumHp >> strength >> movement >> stamina >> maximumStamina
		>> xp >> xpThreshold >> currentRank >> points >> slow >> newSlow >> overloaded
		>> burningTurns >> protection)) return false;
	if (maximumHp < 1 || maximumHp > Constants::SavedRobot::MAX_HEALTH || hp < 0 || hp > maximumHp ||
		strength < 0 || strength > Constants::SavedRobot::MAX_ATTACK || movement < 1 || movement > Constants::SavedRobot::MAX_SPEED ||
		maximumStamina < 1 || maximumStamina > Constants::SavedRobot::MAX_ENERGY || stamina < 0 || stamina > maximumStamina ||
		xpThreshold < 1 || xpThreshold > Constants::SavedRobot::MAX_EXPERIENCE || xp < 0 || xp >= xpThreshold ||
		currentRank < 1 || currentRank > Constants::SavedRobot::MAX_RANK || points < 0 || points > Constants::SavedRobot::MAX_UPGRADE_POINTS ||
		slow < 0 || slow > Constants::SavedRobot::MAX_STATUS_TURNS || newSlow < 0 || newSlow > Constants::SavedRobot::MAX_STATUS_TURNS ||
		(overloaded != 0 && overloaded != 1) || burningTurns < 0 || burningTurns > Constants::SavedRobot::MAX_STATUS_TURNS ||
		protection < 0 || protection > Constants::SavedRobot::MAX_SHIELD) return false;
	health = hp;
	maxHealth = maximumHp;
	attack = strength;
	speed = movement;
	energy = stamina;
	maxEnergy = maximumStamina;
	experience = xp;
	experienceToNextRank = xpThreshold;
	rank = currentRank;
	upgradePoints = points;
	slowdown.restore(slow, newSlow);
	overload.restore(overloaded != 0);
	burning.restore(burningTurns);
	shield.restore(protection);
	return true;
}

void Robot::clearAbilities()
{
	abilities.clear();
}