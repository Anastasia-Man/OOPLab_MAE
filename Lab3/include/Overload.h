#ifndef OVERLOAD_H
#define OVERLOAD_H

#include "StatusBase.h"

class Overload : public StatusBase
{
private:
	bool active;

public:
	Overload();
	void apply(int amount) override;
	bool consumeAbilityBlock() override;
	bool isActive() const override;
	void restore(bool enabled);
	int getAmount() const override;
	const char* getName() const override;
};

#endif