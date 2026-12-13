#ifndef STATUS_BASE_H
#define STATUS_BASE_H

#include "IStatus.h"

class StatusBase : public IStatus
{
public:
	void endTurn(Robot& robot) override;
	bool blocksMovement() const override;
	bool consumeAbilityBlock() override;
	int absorbDamage(int damage) override;
};

#endif