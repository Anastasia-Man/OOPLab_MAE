#ifndef CELL_H
#define CELL_H

#include "Constants.h"
#include "IStatus.h"
#include <random>
#include <vector>
#include <iosfwd>

class Cell
{
private:
	bool walkable;
	int movementCost;
	std::vector<StatusType> statuses;

public:
	Cell(bool walkable, int movementCost = Constants::Cell::MIN_MOVEMENT_COST);
	bool isWalkable() const;
	void setWalkable(bool walkable);
	int getMovementCost() const;
	void setMovementCost(int movementCost);
	bool addStatus(StatusType status);
	bool takeRandomStatus(StatusType& status, std::mt19937& generator);
	void save(std::ostream& output) const;
	bool load(std::istream& input);
	int getStatusCount() const;
};

#endif