#include "Constants.h"
#include "GameField.h"
#include <istream>
#include <ostream>
#include <cstdlib>

GameField::GameField(int initialWidth, int initialHeight)
	: generator(std::random_device{}())
{
	if (initialWidth < Constants::GameField::MIN_FIELD_SIZE)
	{
		initialWidth = Constants::GameField::MIN_FIELD_SIZE;
	}
	if (initialWidth > Constants::GameField::MAX_FIELD_SIZE)
	{
		initialWidth = Constants::GameField::MAX_FIELD_SIZE;
	}
	if (initialHeight < Constants::GameField::MIN_FIELD_SIZE)
	{
		initialHeight = Constants::GameField::MIN_FIELD_SIZE;
	}
	if (initialHeight > Constants::GameField::MAX_FIELD_SIZE)
	{
		initialHeight = Constants::GameField::MAX_FIELD_SIZE;
	}
	width = initialWidth;
	height = initialHeight;
	cells.assign(height, std::vector<Cell>(width, Cell(true)));
}

bool GameField::isInside(int x, int y) const
{
	return x >= 0 && x < width && y >= 0 && y < height;
}

int GameField::getWidth() const { return width; }
int GameField::getHeight() const { return height; }

Cell& GameField::getMutableCell(int x, int y)
{
	return cells.at(y).at(x);
}

const Cell& GameField::getCell(int x, int y) const
{
	return cells.at(y).at(x);
}

void GameField::setCellWalkable(int x, int y, bool walkable)
{
	if (!isInside(x, y)) return;
	if (!walkable && getRobotAt(x, y) != nullptr) return;
	getMutableCell(x, y).setWalkable(walkable);
}

void GameField::setCellMovementCost(int x, int y, int movementCost)
{
	if (!isInside(x, y)) return;
	getMutableCell(x, y).setMovementCost(movementCost);
}

void GameField::generateCellStatuses()
{
	std::uniform_int_distribution<int> chance(0, Constants::GameField::PERCENT_MAX);
	std::uniform_int_distribution<int> statusType(0, Constants::GameField::STATUS_TYPES - 1);
	for (int y = 0; y < height; ++y)
	{
		for (int x = 0; x < width; ++x)
		{
			Cell& cell = getMutableCell(x, y);
			if (!cell.isWalkable() || getRobotAt(x, y) != nullptr) continue;

			int value = chance(generator);
			int amount = 0;
			if (value >= Constants::GameField::STATUS_ONE_PERCENT)
			{
				amount = 2;
			}
			else if (value >= Constants::GameField::STATUS_NONE_PERCENT)
			{
				amount = 1;
			}

			for (int i = 0; i < amount; ++i)
				cell.addStatus(static_cast<StatusType>(statusType(generator)));
		}
	}
}

void GameField::applyCellStatus(Robot* robot, int x, int y)
{
	StatusType status = StatusType::Slowdown;
	if (getMutableCell(x, y).takeRandomStatus(status, generator))
		robot->addStatus(status);
}

void GameField::updateRobotPosition(Robot* robot, RobotPosition& position, int x, int y)
{
	position.setX(x);
	position.setY(y);
	applyCellStatus(robot, x, y);
}

bool GameField::isFreeCell(int x, int y) const
{
	return isInside(x, y) && getCell(x, y).isWalkable() && getRobotAt(x, y) == nullptr;
}

int GameField::countAliveRobots(RobotTeam team) const
{
	int count = 0;
	for (const RobotPosition& position : robotPositions)
	{
		const Robot* robot = position.getRobot();
		if (robot != nullptr && robot->isAlive() && robot->getTeam() == team)
			++count;
	}
	return count;
}

bool GameField::addRobot(Robot* robot, int x, int y, bool applyStatus)
{
	if (robot == nullptr || !robot->isAlive() || !isFreeCell(x, y)) return false;
	if (getRobotPosition(robot) != nullptr) return false;
	robotPositions.emplace_back(robot, x, y);
	if (applyStatus)
	{
		applyCellStatus(robot, x, y);
	}
	return true;
}

std::size_t GameField::findRobotIndexAt(int x, int y) const
{
	if (!isInside(x, y)) return robotPositions.size();
	for (std::size_t index = 0; index < robotPositions.size(); ++index)
	{
		const RobotPosition& position = robotPositions.at(index);
		if (position.getX() == x && position.getY() == y)
			return index;
	}
	return robotPositions.size();
}

Robot* GameField::getRobotAt(int x, int y)
{
	std::size_t index = findRobotIndexAt(x, y);
	if (index == robotPositions.size()) return nullptr;
	return robotPositions.at(index).getRobot();
}

const Robot* GameField::getRobotAt(int x, int y) const
{
	std::size_t index = findRobotIndexAt(x, y);
	if (index == robotPositions.size()) return nullptr;
	return robotPositions.at(index).getRobot();
}

RobotPosition* GameField::getRobotPosition(Robot* robot)
{
	if (robot == nullptr) return nullptr;
	for (RobotPosition& position : robotPositions)
	{
		if (position.getRobot() == robot) return &position;
	}
	return nullptr;
}

void GameField::moveRobot(Robot* robot, int newX, int newY)
{
	if (robot == nullptr || !robot->canMove() || !isInside(newX, newY)) return;
	RobotPosition* position = getRobotPosition(robot);
	if (position == nullptr) return;

	int distance = std::abs(position->getX() - newX) + std::abs(position->getY() - newY);
	if (distance != Constants::GameField::MOVE_DISTANCE || !getCell(newX, newY).isWalkable()) return;

	Robot* targetRobot = getRobotAt(newX, newY);
	if (targetRobot != nullptr)
	{
		robot->interact(*targetRobot);
		removeDeadRobots();
		return;
	}

	updateRobotPosition(robot, *position, newX, newY);
}

bool GameField::teleportRobot(Robot* robot, int newX, int newY)
{
	if (robot == nullptr || !robot->canMove() || !isInside(newX, newY)) return false;
	RobotPosition* position = getRobotPosition(robot);
	if (position == nullptr) return false;
	if (position->getX() == newX && position->getY() == newY) return false;
	if (!isFreeCell(newX, newY)) return false;

	updateRobotPosition(robot, *position, newX, newY);
	return true;
}

void GameField::removeDeadRobots()
{
	for (auto it = robotPositions.begin(); it != robotPositions.end();)
	{
		if (it->getRobot() == nullptr || !it->getRobot()->isAlive())
			it = robotPositions.erase(it);
		else
			++it;
	}
}

const std::vector<RobotPosition>& GameField::getRobotPositions() const
{
	return robotPositions;
}

void GameField::save(std::ostream& output) const
{
	output << width << ' ' << height << '\n';
	for (const std::vector<Cell>& row : cells)
		for (const Cell& cell : row) cell.save(output);
}

bool GameField::load(std::istream& input)
{
	int savedWidth, savedHeight;
	if (!(input >> savedWidth >> savedHeight) || savedWidth != width || savedHeight != height)
		return false;
	std::vector<std::vector<Cell>> loaded(height, std::vector<Cell>(width, Cell(true)));
	for (std::vector<Cell>& row : loaded)
		for (Cell& cell : row)
			if (!cell.load(input)) return false;
	cells.swap(loaded);
	robotPositions.clear();
	return true;
}

bool GameField::addCellStatus(int x, int y, StatusType status)
{
	if (!isInside(x, y) || getRobotAt(x, y) != nullptr) return false;
	return getMutableCell(x, y).addStatus(status);
}

const RobotPosition* GameField::getRobotPosition(const Robot* robot) const
{
	if (robot == nullptr) return nullptr;
	for (const RobotPosition& position : robotPositions)
		if (position.getRobot() == robot) return &position;
	return nullptr;
}