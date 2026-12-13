#ifndef TELEPORT_H
#define TELEPORT_H

#include "IAbility.h"

class Teleport : public IAbility
{
private:
	int energyCost;

public:
	Teleport();
	bool use(Robot& robot, GameField& field, int x, int y) override;
	void upgrade() override;
	int getEnergyCost() const override;
	const char* getName() const override;
	bool requiresTarget() const override;
};

#endif