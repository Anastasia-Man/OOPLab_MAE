#ifndef GAME_FIELD_H
#define GAME_FIELD_H

#include "Cell.h"
#include "RobotPosition.h"
#include <cstddef>
#include <random>
#include <vector>
#include <iosfwd>

class GameField
{
private:
	int width;
	int height;
	std::vector<std::vector<Cell>> cells;
	std::vector<RobotPosition> robotPositions;
	std::mt19937 generator;

	bool isInside(int x, int y) const;
	Cell& getMutableCell(int x, int y);
	std::size_t findRobotIndexAt(int x, int y) const;
	void applyCellStatus(Robot* robot, int x, int y);
	void updateRobotPosition(Robot* robot, RobotPosition& position, int x, int y);

public:
	GameField(int width, int height);
	int getWidth() const;
	int getHeight() const;
	const Cell& getCell(int x, int y) const;
	void setCellWalkable(int x, int y, bool walkable);
	void setCellMovementCost(int x, int y, int movementCost);
	void generateCellStatuses();
	bool addCellStatus(int x, int y, StatusType status);
	bool isFreeCell(int x, int y) const;
	int countAliveRobots(RobotTeam team) const;
	bool addRobot(Robot* robot, int x, int y, bool applyStatus = true);
	Robot* getRobotAt(int x, int y);
	const Robot* getRobotAt(int x, int y) const;
	RobotPosition* getRobotPosition(Robot* robot);
	const RobotPosition* getRobotPosition(const Robot* robot) const;
	void moveRobot(Robot* robot, int newX, int newY);
	bool teleportRobot(Robot* robot, int newX, int newY);
	void removeDeadRobots();
	void save(std::ostream& output) const;
	bool load(std::istream& input);
	const std::vector<RobotPosition>& getRobotPositions() const;
};

#endif