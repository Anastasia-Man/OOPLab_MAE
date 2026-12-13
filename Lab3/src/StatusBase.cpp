#include "StatusBase.h"

void StatusBase::endTurn(Robot&) {}
bool StatusBase::blocksMovement() const { return false; }
bool StatusBase::consumeAbilityBlock() { return false; }
int StatusBase::absorbDamage(int damage) { return damage; }