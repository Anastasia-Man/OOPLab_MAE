#ifndef RANGED_ATTACK_H
#define RANGED_ATTACK_H

#include "IAbility.h"

class RangedAttack : public IAbility
{
private:
	int damage;

public:
	RangedAttack();
	bool use(Robot& robot, GameField& field, int x, int y) override;
	void upgrade() override;
	int getEnergyCost() const override;
	const char* getName() const override;
	bool requiresTarget() const override;
};

#endif