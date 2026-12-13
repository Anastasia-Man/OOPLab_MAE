#ifndef COMPUTER_CONTROLLER_H
#define COMPUTER_CONTROLLER_H

#include "GameField.h"
#include <list>

class ComputerController
{
private:
	GameField& field;

	void moveTowards(Robot& robot, Robot& target);
	void useEnemyAbility(Robot& enemy, Robot& player);

public:
	ComputerController(GameField& field);
	void allyTurn(Robot& ally, Robot& player);
	void enemyTurn(std::list<Robot>& enemies, Robot& player);
};

#endif