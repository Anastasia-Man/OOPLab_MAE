#include "Slowdown.h"

Slowdown::Slowdown() : remainingTurns(0), newlyAppliedTurns(0) {}

void Slowdown::apply(int amount)
{
	if (amount > 0)
	{
		newlyAppliedTurns += amount;
	}
}

void Slowdown::endTurn(Robot&)
{
	if (remainingTurns > 0)
	{
		--remainingTurns;
	}
	remainingTurns += newlyAppliedTurns;
	newlyAppliedTurns = 0;
}

bool Slowdown::blocksMovement() const
{
	return remainingTurns > 0 || newlyAppliedTurns > 0;
}

bool Slowdown::isActive() const { return blocksMovement(); }
int Slowdown::getAmount() const { return remainingTurns + newlyAppliedTurns; }
const char* Slowdown::getName() const { return "Slowdown"; }

int Slowdown::getRemainingTurns() const { return remainingTurns; }
int Slowdown::getNewlyAppliedTurns() const { return newlyAppliedTurns; }
void Slowdown::restore(int remaining, int newlyApplied)
{
	remainingTurns = remaining;
	newlyAppliedTurns = newlyApplied;
}