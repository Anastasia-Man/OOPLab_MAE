#ifndef HEALING_H
#define HEALING_H

#include "IAbility.h"

class Healing : public IAbility
{
private:
	int healing;

public:
	Healing();
	bool use(Robot& robot, GameField& field, int x, int y) override;
	void upgrade() override;
	int getEnergyCost() const override;
	const char* getName() const override;
	bool requiresTarget() const override;
};

#endif