#ifndef GAME_H
#define GAME_H

#include "Command.h"
#include "Constants.h"
#include "DifficultySettings.h"
#include "Level.h"
#include "SaveManager.h"
#include <list>
#include <string>

template <class LevelGenerator, int LevelCount>
class Game
{
public:
	enum class Progress
	{
		Playing,
		NextLevel,
		Victory,
		Defeat,
		LevelError
	};

private:
	LevelGenerator generator;
	DifficultySettings difficulty;
	SaveManager saveManager;
	std::list<Level> levels;
	int currentLevel;
	bool activeTurn;
	bool nextLevel();

public:
	Game();
	bool startNew(const DifficultySettings& options = DifficultySettings());
	bool load(const std::string& path, int& viewMode);
	bool save(const std::string& path, int viewMode) const;
	Progress advance();
	template <class TurnHandler, class ProgressHandler>
	void run(TurnHandler processTurn, ProgressHandler reportProgress);
	void beginTurn();
	void endTurn();
	bool move(Command direction);
	bool useAbility(int index, int x, int y);
	bool chooseInitialAbility(int index);
	bool learnOrUpgrade(int index);
	bool skipUnavailableUpgrade();
	bool hasUpgrades() const;
	int getCurrentLevel() const;
	const char* getMode() const;
	const DifficultySettings& getDifficulty() const;
	Level& getLevel();
	const Level& getLevel() const;
};

#include "Game.tpp"
#endif