#include "Constants.h"
#include "Cell.h"
#include <istream>
#include <ostream>

Cell::Cell(bool isWalkable, int initialMovementCost)
	: walkable(isWalkable), movementCost(Constants::Cell::MIN_MOVEMENT_COST)
{
	setMovementCost(initialMovementCost);
}

bool Cell::isWalkable() const { return walkable; }

void Cell::setWalkable(bool isWalkable)
{
	walkable = isWalkable;
	if (!walkable)
	{
		statuses.clear();
	}
}

int Cell::getMovementCost() const { return movementCost; }

void Cell::setMovementCost(int newMovementCost)
{
	if (newMovementCost < Constants::Cell::MIN_MOVEMENT_COST)
	{
		newMovementCost = Constants::Cell::MIN_MOVEMENT_COST;
	}
	if (newMovementCost > Constants::Cell::MAX_MOVEMENT_COST)
	{
		newMovementCost = Constants::Cell::MAX_MOVEMENT_COST;
	}
	movementCost = newMovementCost;
}

bool Cell::addStatus(StatusType status)
{
	if (!walkable || statuses.size() >= Constants::Cell::MAX_STATUSES)
	{
		return false;
	}
	statuses.push_back(status);
	return true;
}

bool Cell::takeRandomStatus(StatusType& status, std::mt19937& generator)
{
	if (statuses.empty())
	{
		return false;
	}
	std::uniform_int_distribution<int> randomIndex(0, static_cast<int>(statuses.size()) - 1);
	int index = randomIndex(generator);
	status = statuses.at(index);
	statuses.erase(statuses.begin() + index);
	return true;
}

int Cell::getStatusCount() const
{
	return static_cast<int>(statuses.size());
}

void Cell::save(std::ostream& output) const
{
	output << (walkable ? 1 : 0) << ' ' << movementCost << ' ' << statuses.size();
	for (StatusType status : statuses) output << ' ' << static_cast<int>(status);
	output << '\n';
}

bool Cell::load(std::istream& input)
{
	int passable, cost, count;
	if (!(input >> passable >> cost >> count) || (passable != 0 && passable != 1) ||
		cost < 1 || cost > 3 || count < 0 || count > 2 || (!passable && count)) return false;
	std::vector<StatusType> loaded;
	for (int i = 0; i < count; ++i)
	{
		int type;
		if (!(input >> type) || type < 0 || type > 3)
		{
			return false;
		}
		loaded.push_back(static_cast<StatusType>(type));
	}
	walkable = passable != 0;
	movementCost = cost;
	statuses = loaded;
	return true;
}