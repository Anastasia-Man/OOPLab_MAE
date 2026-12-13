#ifndef ROBOT_POSITION_H
#define ROBOT_POSITION_H

#include "Robot.h"

class RobotPosition
{
private:
	Robot* robot;
	int x;
	int y;

	friend class GameField;
	void setX(int newX);
	void setY(int newY);

public:
	RobotPosition(Robot* robot, int x, int y);
	Robot* getRobot() const;
	int getX() const;
	int getY() const;
};

#endif