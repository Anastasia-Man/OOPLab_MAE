#ifndef IABILITY_H
#define IABILITY_H

class Robot;
class GameField;

class IAbility
{
public:
	virtual ~IAbility() = 0;
	virtual bool use(Robot& robot, GameField& field, int x, int y) = 0;
	virtual void upgrade() = 0;
	virtual int getEnergyCost() const = 0;
	virtual const char* getName() const = 0;
	virtual bool requiresTarget() const = 0;
};

#endif