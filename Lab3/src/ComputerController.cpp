#include "Constants.h"
#include "ComputerController.h"
#include <cstdlib>

ComputerController::ComputerController(GameField& gameField) : field(gameField) {}

void ComputerController::moveTowards(Robot& robot, Robot& target)
{
	if (!robot.canMove() || !target.isAlive())
	{
		return;
	}
	int remainingMovement = robot.getSpeed();

	while (remainingMovement > 0 && robot.canMove())
	{
		RobotPosition* position = field.getRobotPosition(&robot);
		RobotPosition* targetPosition = field.getRobotPosition(&target);
		if (position == nullptr || targetPosition == nullptr)
		{
			return;
		}
		int x = position->getX();
		int y = position->getY();
		int targetX = targetPosition->getX();
		int targetY = targetPosition->getY();
		bool moved = false;

		for (int direction = 0; direction < Constants::ComputerController::DIRECTION_COUNT; ++direction)
		{
			int newX = x;
			int newY = y;
			if (direction == Constants::ComputerController::HORIZONTAL_DIRECTION && x != targetX)
			{
				newX += targetX > x ? 1 : -1;
			}
			else if (direction == Constants::ComputerController::VERTICAL_DIRECTION && y != targetY)
			{
				newY += targetY > y ? 1 : -1;
			}
			else continue;

			if (newX < 0 || newX >= field.getWidth() ||
				newY < 0 || newY >= field.getHeight()) continue;
			const Cell& cell = field.getCell(newX, newY);
			if (!cell.isWalkable())
			{
				continue;
			}
			int movementCost = cell.getMovementCost();
			if (movementCost > remainingMovement)
			{
				continue;
			}

			Robot* cellRobot = field.getRobotAt(newX, newY);
			field.moveRobot(&robot, newX, newY);
			if (cellRobot != nullptr)
			{
				return;
			}
			remainingMovement -= movementCost;
			moved = true;
			break;
		}
		if (!moved)
		{
			return;
		}
	}
}

void ComputerController::useEnemyAbility(Robot& enemy, Robot& player)
{
	const IAbility* ability = enemy.getAbility(Constants::ComputerController::FIRST_ABILITY);
	if (ability == nullptr || !enemy.isAlive())
	{
		return;
	}
	RobotPosition* position = field.getRobotPosition(&enemy);
	RobotPosition* target = field.getRobotPosition(&player);
	if (position == nullptr || target == nullptr)
	{
		return;
	}

	if (!ability->requiresTarget())
	{
		if (enemy.getHealth() < enemy.getMaxHealth())
			enemy.useAbility(Constants::ComputerController::FIRST_ABILITY, field, position->getX(), position->getY());
		return;
	}
	if (!enemy.canMove())
	{
		return;
	}
	int distance = std::abs(position->getX() - target->getX())
		+ std::abs(position->getY() - target->getY());
	if (distance <= Constants::ComputerController::TELEPORT_MIN_DISTANCE)
	{
		return;
	}

	int bestX = position->getX();
	int bestY = position->getY();
	int bestDistance = distance;
	for (int y = 0; y < field.getHeight(); ++y)
	{
		for (int x = 0; x < field.getWidth(); ++x)
		{
			if (std::abs(x - position->getX()) > Constants::ComputerController::TELEPORT_RADIUS ||
				std::abs(y - position->getY()) > Constants::ComputerController::TELEPORT_RADIUS) continue;
			if (!field.isFreeCell(x, y))
			{
				continue;
			}
			int newDistance = std::abs(x - target->getX()) + std::abs(y - target->getY());
			if (newDistance < bestDistance)
			{
				bestDistance = newDistance;
				bestX = x;
				bestY = y;
			}
		}
	}
	if (bestDistance < distance)
		enemy.useAbility(Constants::ComputerController::FIRST_ABILITY, field, bestX, bestY);
}

void ComputerController::allyTurn(Robot& ally, Robot& player)
{
	moveTowards(ally, player);
}

void ComputerController::enemyTurn(std::list<Robot>& enemies, Robot& player)
{
	for (Robot& enemy : enemies)
	{
		if (!player.isAlive())
		{
			return;
		}
		if (!enemy.isAlive())
		{
			continue;
		}
		useEnemyAbility(enemy, player);
		moveTowards(enemy, player);
	}
}