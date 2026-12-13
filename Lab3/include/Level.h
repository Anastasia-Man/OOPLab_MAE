#ifndef GAME_LEVEL_H
#define GAME_LEVEL_H
#include "AbilityCollection.h"
#include "ComputerController.h"
#include "FactoryController.h"
#include "LevelData.h"
#include "DifficultySettings.h"
#include <random>
#include "PlayerController.h"
#include <iosfwd>
#include <list>
class Level
{
private:
	LevelData data;
	DifficultySettings difficulty;
	std::mt19937 generator;
	GameField field;
	AbilityCollection abilities;
	Robot player;
	Robot ally;
	std::list<Robot> enemies;
	RobotFactory factory;
	PlayerController playerController;
	ComputerController computerController;
	FactoryController factoryController;
	void initialize();
	bool restoreRobot(Robot& robot, std::istream& input, bool required);
public:
	Level(const LevelData& data, bool createObjects, const DifficultySettings& options = DifficultySettings());
	Level(const Level&) = delete;
	Level& operator=(const Level&) = delete;
	Robot& getPlayer();
	const Robot& getPlayer() const;
	GameField& getField();
	const GameField& getField() const;
	const RobotFactory& getFactory() const;
	PlayerController& getController();
	AbilityCollection& getAbilities();
	const AbilityCollection& getAbilities() const;
	bool enemiesAlive() const;
	void beginTurn();
	void finishTurn();
	void copyPlayerProgress(const Level& previous);
	void save(std::ostream& output) const;
	bool load(std::istream& input, bool hasAbilityFlag = true);
	const LevelData& getData() const;
};
#endif