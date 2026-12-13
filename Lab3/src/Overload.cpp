#include "Overload.h"

Overload::Overload() : active(false) {}

void Overload::apply(int amount)
{
	if (amount > 0)
	{
		active = true;
	}
}

bool Overload::consumeAbilityBlock()
{
	if (!active)
	{
		return false;
	}
	active = false;
	return true;
}

bool Overload::isActive() const { return active; }
int Overload::getAmount() const { return active ? 1 : 0; }
const char* Overload::getName() const { return "Overload"; }

void Overload::restore(bool enabled) { active = enabled; }