#ifndef SHIELD_H
#define SHIELD_H

#include "StatusBase.h"

class Shield : public StatusBase
{
private:
	int protection;

public:
	Shield();
	void apply(int amount) override;
	int absorbDamage(int damage) override;
	bool isActive() const override;
	void restore(int amount);
	int getAmount() const override;
	const char* getName() const override;
};

#endif