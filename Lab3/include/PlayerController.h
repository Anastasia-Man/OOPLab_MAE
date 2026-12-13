#ifndef PLAYER_CONTROLLER_H
#define PLAYER_CONTROLLER_H
#include "AbilityCollection.h"
#include "GameField.h"
#include "DifficultySettings.h"
class PlayerController
{
private:
	Robot& player;
	GameField& field;
	AbilityCollection& abilities;
	const DifficultySettings& difficulty;
	int movementLeft;
	bool abilityUsed;
	void awardExperience(int enemiesBefore);
public:
	PlayerController(Robot& player, GameField& field, AbilityCollection& abilities,
		const DifficultySettings& difficulty);
	void beginTurn();
	int getMovementLeft() const;
	bool restoreMovement(int movement);
	bool hasUsedAbility() const;
	bool restoreAbilityUse(bool used);
	bool move(int dx, int dy);
	bool useAbility(int index, int x, int y);
	bool chooseAbility(int index);
	bool learnOrUpgrade(int index);
};
#endif