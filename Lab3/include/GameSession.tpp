template <class LevelGenerator, int LevelCount>
GameSession<LevelGenerator, LevelCount>::GameSession(CommandInput& commands, Renderer& gameRenderer)
	: input(commands), renderer(gameRenderer) {}

template <class LevelGenerator, int LevelCount>
bool GameSession<LevelGenerator, LevelCount>::chooseInitialAbility()
{
	renderer.showMessage("Choose your first ability:");
	while (true)
	{
		renderer.showAbilityChoices(game.getLevel().getAbilities(), game.getLevel().getPlayer());
		int choice;
		if (!input.readNumber(choice)) return false;
		if (game.chooseInitialAbility(choice - 1)) return true;
		renderer.showMessage("Unknown ability.");
	}
}

template <class LevelGenerator, int LevelCount>
bool GameSession<LevelGenerator, LevelCount>::startNew(const DifficultySettings& difficulty)
{
	if (!game.startNew(difficulty)) return false;
	renderer.restoreViewMode(0);
	if (!chooseInitialAbility()) return false;
	renderer.showDifficulty(game.getDifficulty());
	return true;
}

template <class LevelGenerator, int LevelCount>
bool GameSession<LevelGenerator, LevelCount>::load(const std::string& path)
{
	int view = renderer.getViewMode();
	if (!game.load(path, view)) return false;
	renderer.restoreViewMode(view);
	renderer.showDifficulty(game.getDifficulty());
	return true;
}

template <class LevelGenerator, int LevelCount>
bool GameSession<LevelGenerator, LevelCount>::processUpgrades()
{
	while (game.hasUpgrades())
	{
		if (game.skipUnavailableUpgrade())
		{
			renderer.showMessage("All abilities learned. Upgrades are disabled.");
			continue;
		}
		renderer.showMessage(game.getDifficulty().blocksUpgrades() ?
			"Rank increased. Choose a new ability:" :
			"Rank increased. Choose a new ability or upgrade an existing one:");
		renderer.showAbilityChoices(game.getLevel().getAbilities(), game.getLevel().getPlayer(),
			!game.getDifficulty().blocksUpgrades());
		int choice;
		if (!input.readNumber(choice)) return false;
		if (!game.learnOrUpgrade(choice - 1))
		{
			renderer.showMessage("Invalid ability choice.");
		}
	}
	return true;
}

template <class LevelGenerator, int LevelCount>
void GameSession<LevelGenerator, LevelCount>::useAbility()
{
	const Robot& robot = game.getLevel().getPlayer();
	renderer.showAbilities(robot);
	int chosen;
	if (!input.readNumber(chosen))
	{
		renderer.showMessage("Incorrect ability number.");
		return;
	}
	const IAbility* ability = chosen >= 1 ? robot.getAbility(chosen - 1) : nullptr;
	if (ability == nullptr)
	{
		renderer.showMessage("Incorrect ability number.");
		return;
	}
	int x = 0;
	int y = 0;
	if (ability->requiresTarget())
	{
		renderer.showPrompt("Target X Y: ");
		if (!input.readCoordinates(x, y))
		{
			renderer.showMessage("Incorrect coordinates.");
			return;
		}
	}
	if (!game.useAbility(chosen - 1, x, y))
	{
		renderer.showMessage("Ability failed or blocked.");
	}
}

template <class LevelGenerator, int LevelCount>
void GameSession<LevelGenerator, LevelCount>::saveGame()
{
	renderer.showPrompt("Save file: ");
	std::string path;
	if (!input.readPath(path))
	{
		renderer.showMessage("Invalid file name.");
		return;
	}
	renderer.showMessage(game.save(path, renderer.getViewMode()) ?
		"Game saved." : "Could not save game.");
}

template <class LevelGenerator, int LevelCount>
void GameSession<LevelGenerator, LevelCount>::loadGame()
{
	renderer.showPrompt("Load file: ");
	std::string path;
	if (!input.readPath(path))
	{
		renderer.showMessage("Invalid file name.");
		return;
	}
	renderer.showMessage(load(path) ?
		"Game loaded." : "Invalid save file. Current game was not changed.");
}

template <class LevelGenerator, int LevelCount>
void GameSession<LevelGenerator, LevelCount>::reportProgress(
	typename Game<LevelGenerator, LevelCount>::Progress progress)
{
	if (progress == Game<LevelGenerator, LevelCount>::Progress::Defeat)
	{
		renderer.showMessage("Defeat. Your robot was destroyed.");
	}
	else if (progress == Game<LevelGenerator, LevelCount>::Progress::Victory)
	{
		renderer.showMessage("All levels completed. Victory!");
	}
	else if (progress == Game<LevelGenerator, LevelCount>::Progress::LevelError)
	{
		renderer.showMessage("Could not open next level.");
	}
	else if (progress == Game<LevelGenerator, LevelCount>::Progress::NextLevel)
	{
		renderer.showMessage(game.getDifficulty().keepsStatuses() ?
			"Next level started. Energy restored; statuses kept." :
			"Next level started. Energy restored and statuses cleared.");
	}
}

template <class LevelGenerator, int LevelCount>
bool GameSession<LevelGenerator, LevelCount>::processTurn()
{
	if (!processUpgrades())
	{
		return false;
	}
	game.beginTurn();
	Level& level = game.getLevel();
	renderer.showLevel(game.getCurrentLevel(), game.getMode());
	renderer.showDifficulty(game.getDifficulty());
	renderer.render(level.getField(), level.getFactory());
	renderer.renderRobotInfo(level.getPlayer());
	renderer.showControls(input.getCommandHelp(), level.getController().getMovementLeft(),
		level.getPlayer().getEnergy());
	Command command = input.readCommand();
	if (command == Command::EndOfInput || command == Command::Menu)
	{
		return false;
	}
	if (command == Command::EndTurn)
	{
		game.endTurn();
	}
	else if (command == Command::Up || command == Command::Down ||
		command == Command::Left || command == Command::Right)
	{
		if (!game.move(command))
		{
			renderer.showMessage("Cannot move to this cell.");
		}
	}
	else if (command == Command::Ability)
	{
		useAbility();
	}
	else if (command == Command::View)
	{
		renderer.nextViewMode();
	}
	else if (command == Command::Save)
	{
		saveGame();
	}
	else if (command == Command::Load)
	{
		loadGame();
	}
	else
	{
		renderer.showMessage("Unknown command.");
	}
	return true;
}

template <class LevelGenerator, int LevelCount>
void GameSession<LevelGenerator, LevelCount>::run()
{
	game.run(
		[this]() { return processTurn(); },
		[this](typename Game<LevelGenerator, LevelCount>::Progress progress)
		{
			reportProgress(progress);
		});
}