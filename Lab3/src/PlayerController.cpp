#include "PlayerController.h"
#include "Constants.h"

PlayerController::PlayerController(Robot& playerRobot, GameField& gameField,
	AbilityCollection& availableAbilities, const DifficultySettings& options)
	: player(playerRobot), field(gameField), abilities(availableAbilities), difficulty(options),
	  movementLeft(0), abilityUsed(false) {}

void PlayerController::beginTurn()
{
	movementLeft = player.canMove() ? player.getSpeed() : 0;
	abilityUsed = false;
}

int PlayerController::getMovementLeft() const { return movementLeft; }
bool PlayerController::hasUsedAbility() const { return abilityUsed; }
bool PlayerController::restoreAbilityUse(bool used)
{
	abilityUsed = used;
	return true;
}

bool PlayerController::restoreMovement(int movement)
{
	if (movement < 0 || movement > player.getSpeed())
	{
		return false;
	}
	movementLeft = movement;
	return true;
}

void PlayerController::awardExperience(int enemiesBefore)
{
	int defeated = enemiesBefore - field.countAliveRobots(RobotTeam::Enemy);
	for (int i = 0; i < defeated; ++i)
		player.addExperience(Constants::PlayerController::EXPERIENCE_FOR_KILL);
}

bool PlayerController::move(int dx, int dy)
{
	if ((dx != 0 && dy != 0) || (dx == 0 && dy == 0) ||
		dx < -1 || dx > 1 || dy < -1 || dy > 1 ||
		movementLeft <= 0 || !player.canMove()) return false;
	RobotPosition* position = field.getRobotPosition(&player);
	if (position == nullptr)
	{
		return false;
	}
	int x = position->getX() + dx;
	int y = position->getY() + dy;
	if (x < 0 || x >= field.getWidth() || y < 0 || y >= field.getHeight() ||
		!field.getCell(x, y).isWalkable()) return false;
	int enemiesBefore = field.countAliveRobots(RobotTeam::Enemy);
	if (field.getRobotAt(x, y) != nullptr)
	{
		field.moveRobot(&player, x, y);
		awardExperience(enemiesBefore);
		movementLeft = 0;
		return true;
	}
	int cost = field.getCell(x, y).getMovementCost();
	if (cost > movementLeft)
	{
		return false;
	}
	field.moveRobot(&player, x, y);
	movementLeft -= cost;
	return true;
}

bool PlayerController::useAbility(int index, int x, int y)
{
	if (index < 0 || index >= static_cast<int>(player.getAbilityCount()) ||
		(difficulty.limitsAbility() && abilityUsed)) return false;
	int enemiesBefore = field.countAliveRobots(RobotTeam::Enemy);
	if (!player.useAbility(static_cast<std::size_t>(index), field, x, y))
	{
		return false;
	}
	awardExperience(enemiesBefore);
	abilityUsed = true;
	return true;
}

bool PlayerController::chooseAbility(int index)
{
	IAbility* ability = abilities.getPlayerAbility(index);
	if (ability == nullptr || player.getAbilityCount() != 0)
	{
		return false;
	}
	player.addAbility(ability);
	return true;
}

bool PlayerController::learnOrUpgrade(int index)
{
	if (player.getUpgradePoints() <= 0)
	{
		return false;
	}
	IAbility* ability = abilities.getPlayerAbility(index);
	if (ability == nullptr)
	{
		return false;
	}
	if (player.hasAbility(ability))
	{
		if (difficulty.blocksUpgrades() || !abilities.upgradeAbility(index))
		{
			return false;
		}
	}
	else player.addAbility(ability);
	player.useUpgradePoint();
	return true;
}