#ifndef ISTATUS_H
#define ISTATUS_H

enum class StatusType
{
	Slowdown,
	Overload,
	Burning,
	Shield
};

class Robot;

class IStatus
{
public:
	virtual ~IStatus() = 0;
	virtual void apply(int amount) = 0;
	virtual void endTurn(Robot& robot) = 0;
	virtual bool blocksMovement() const = 0;
	virtual bool consumeAbilityBlock() = 0;
	virtual int absorbDamage(int damage) = 0;
	virtual bool isActive() const = 0;
	virtual int getAmount() const = 0;
	virtual const char* getName() const = 0;
};

#endif