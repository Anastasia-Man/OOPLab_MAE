#include "Constants.h"
#include "Burning.h"
#include "Robot.h"

Burning::Burning(int initialDuration) : duration(initialDuration > 0 ? initialDuration : Constants::Burning::MIN_DURATION), turns(0) {}

void Burning::apply(int amount)
{
	if (amount > 0)
	{
		turns += duration * amount;
	}
}

void Burning::endTurn(Robot& robot)
{
	if (turns <= 0)
	{
		return;
	}
	robot.takeDamage(Constants::Burning::DAMAGE_PER_TURN);
	--turns;
}

bool Burning::isActive() const { return turns > 0; }
int Burning::getAmount() const { return turns; }
const char* Burning::getName() const { return "Burning"; }

void Burning::restore(int remaining) { turns = remaining; }