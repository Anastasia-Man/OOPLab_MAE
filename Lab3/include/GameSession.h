#ifndef GAME_SESSION_H
#define GAME_SESSION_H

#include "CommandInput.h"
#include "Game.h"
#include "Renderer.h"
#include <string>

template <class LevelGenerator, int LevelCount>
class GameSession
{
private:
	Game<LevelGenerator, LevelCount> game;
	CommandInput& input;
	Renderer& renderer;
	bool chooseInitialAbility();
	bool processUpgrades();
	void useAbility();
	void saveGame();
	void loadGame();
	bool processTurn();
	void reportProgress(typename Game<LevelGenerator, LevelCount>::Progress progress);

public:
	GameSession(CommandInput& commands, Renderer& gameRenderer);
	bool startNew(const DifficultySettings& difficulty);
	bool load(const std::string& path);
	void run();
};

#include "GameSession.tpp"
#endif