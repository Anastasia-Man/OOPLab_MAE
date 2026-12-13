#include "RobotPosition.h"

RobotPosition::RobotPosition(Robot* placedRobot, int initialX, int initialY)
{
	robot = placedRobot;
	x = initialX;
	y = initialY;
}

Robot* RobotPosition::getRobot() const { return robot; }
int RobotPosition::getX() const { return x; }
int RobotPosition::getY() const { return y; }
void RobotPosition::setX(int newX)
{
	x = newX;
}

void RobotPosition::setY(int newY)
{
	y = newY;
}