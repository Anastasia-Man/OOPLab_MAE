#ifndef APPLICATION_H
#define APPLICATION_H
#include "CommandInput.h"
#include "Renderer.h"
#include "GameSession.h"
#include "Constants.h"
#include "DifficultySettings.h"
#include "FixedLevelGenerator.h"
#include "RandomLevelGenerator.h"
#include "EndlessLevelGenerator.h"
class Application
{
private:
	CommandInput input;
	Renderer renderer;
	SaveManager saveManager;
	bool chooseDifficulty(DifficultySettings& difficulty);
	template <class Generator, int Count>
	void play(bool loading, const std::string& path)
	{
		GameSession<Generator, Count> game(input, renderer);
		DifficultySettings difficulty;
		if (!loading && !chooseDifficulty(difficulty))
		{
			return;
		}
		bool opened = loading ? game.load(path) : game.startNew(difficulty);
		if (opened)
		{
			game.run();
		}
		else renderer.showMessage(loading ? "Invalid save file." : "Could not start level.");
	}
public:
	Application();
	void run();
};
#endif