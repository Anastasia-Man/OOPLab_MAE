#include "Application.h"
Application::Application()
{
	input.loadControls("controls.txt");
}

bool Application::chooseDifficulty(DifficultySettings& difficulty)
{
	while (true)
	{
		renderer.showDifficultyMenu();
		int choice;
		if (!input.readNumber(choice))
		{
			return false;
		}
		if (difficulty.choose(choice))
		{
			return true;
		}
		renderer.showMessage("Choose a difficulty from 1 to 4.");
	}
}

void Application::run()
{
	if (input.usedDefaultControls())
		renderer.showMessage("Control file missing or invalid. Default keys are used.");
	while (true)
	{
		renderer.showMenu();
		int choice;
		if (!input.readNumber(choice))
		{
			return;
		}
		if (choice == Constants::Menu::EXIT)
		{
			return;
		}
		if (choice == Constants::Menu::FIXED_LEVELS)
		{
			play<FixedLevelGenerator, Constants::GameLoop::FIXED_LEVELS>(false, "");
		}
		else if (choice == Constants::Menu::RANDOM_LEVELS)
		{
			play<RandomLevelGenerator, Constants::GameLoop::RANDOM_LEVELS>(false, "");
		}
		else if (choice == Constants::Menu::ENDLESS_MODE)
		{
			play<EndlessLevelGenerator, Constants::GameLoop::ENDLESS_LEVELS>(false, "");
		}
		else if (choice == Constants::Menu::LOAD_GAME)
		{
			renderer.showPrompt("Load file: ");
			std::string path, mode;
			if (!input.readPath(path) || !saveManager.readMode(path, mode))
			{
				renderer.showMessage("Invalid save file.");
				continue;
			}
			if (mode == "fixed")
			{
				play<FixedLevelGenerator, Constants::GameLoop::FIXED_LEVELS>(true, path);
			}
			else if (mode == "random")
			{
				play<RandomLevelGenerator, Constants::GameLoop::RANDOM_LEVELS>(true, path);
			}
			else if (mode == "endless")
			{
				play<EndlessLevelGenerator, Constants::GameLoop::ENDLESS_LEVELS>(true, path);
			}
		}
		else renderer.showMessage("Unknown menu item.");
	}
}