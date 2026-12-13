#ifndef BURNING_H
#define BURNING_H

#include "Constants.h"
#include "StatusBase.h"

class Burning : public StatusBase
{
private:
	int duration;
	int turns;

public:
	Burning(int duration = Constants::Burning::DEFAULT_DURATION);
	void apply(int amount) override;
	void endTurn(Robot& robot) override;
	bool isActive() const override;
	void restore(int remaining);
	int getAmount() const override;
	const char* getName() const override;
};

#endif