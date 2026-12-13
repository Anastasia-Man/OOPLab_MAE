#ifndef AREA_ATTACK_H
#define AREA_ATTACK_H

#include "IAbility.h"

class AreaAttack : public IAbility
{
private:
	int radius;

public:
	AreaAttack();
	bool use(Robot& robot, GameField& field, int x, int y) override;
	void upgrade() override;
	int getEnergyCost() const override;
	const char* getName() const override;
	bool requiresTarget() const override;
};

#endif