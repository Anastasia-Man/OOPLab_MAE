#include "Shield.h"

Shield::Shield() : protection(0) {}

void Shield::apply(int amount)
{
	if (amount > 0)
	{
		protection += amount;
	}
}

int Shield::absorbDamage(int damage)
{
	if (damage <= 0 || protection <= 0)
	{
		return damage;
	}
	if (damage >= protection)
	{
		damage -= protection;
		protection = 0;
		return damage;
	}
	protection -= damage;
	return 0;
}

bool Shield::isActive() const { return protection > 0; }
int Shield::getAmount() const { return protection; }
const char* Shield::getName() const { return "Shield"; }

void Shield::restore(int amount) { protection = amount; }