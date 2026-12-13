#ifndef SLOWDOWN_H
#define SLOWDOWN_H

#include "StatusBase.h"

class Slowdown : public StatusBase
{
private:
	int remainingTurns;
	int newlyAppliedTurns;

public:
	Slowdown();
	void apply(int amount) override;
	void endTurn(Robot& robot) override;
	bool blocksMovement() const override;
	bool isActive() const override;
	int getRemainingTurns() const;
	int getNewlyAppliedTurns() const;
	void restore(int remaining, int newlyApplied);
	int getAmount() const override;
	const char* getName() const override;
};

#endif