template <class LevelGenerator, int LevelCount>
Game<LevelGenerator, LevelCount>::Game()
	: currentLevel(1), activeTurn(false) {}

template <class LevelGenerator, int LevelCount>
bool Game<LevelGenerator, LevelCount>::startNew(const DifficultySettings& options)
{
	LevelData data;
	if (!generator.generate(1, data))
	{
		return false;
	}
	levels.clear();
	difficulty = options;
	levels.emplace_back(data, true, difficulty);
	currentLevel = 1;
	activeTurn = false;
	return true;
}

template <class LevelGenerator, int LevelCount>
bool Game<LevelGenerator, LevelCount>::load(const std::string& path, int& viewMode)
{
	int loadedLevel = currentLevel;
	int loadedView = viewMode;
	bool loadedTurn = activeTurn;
	if (!saveManager.load(path, generator.getMode(), LevelCount, loadedLevel,
		loadedTurn, loadedView, levels, difficulty)) return false;
	currentLevel = loadedLevel;
	activeTurn = loadedTurn;
	viewMode = loadedView;
	return true;
}

template <class LevelGenerator, int LevelCount>
bool Game<LevelGenerator, LevelCount>::save(const std::string& path, int viewMode) const
{
	if (levels.empty())
	{
		return false;
	}
	return saveManager.save(path, generator.getMode(), currentLevel,
		activeTurn, viewMode, levels.front(), difficulty);
}

template <class LevelGenerator, int LevelCount>
bool Game<LevelGenerator, LevelCount>::nextLevel()
{
	if (currentLevel >= Constants::GameLoop::MAX_LEVEL_NUMBER)
	{
		return false;
	}
	LevelData data;
	if (!generator.generate(currentLevel + 1, data))
	{
		return false;
	}
	levels.emplace_front(data, true, difficulty);
	auto previous = levels.begin();
	++previous;
	levels.front().copyPlayerProgress(*previous);
	levels.erase(previous);
	++currentLevel;
	activeTurn = false;
	return true;
}

template <class LevelGenerator, int LevelCount>
typename Game<LevelGenerator, LevelCount>::Progress Game<LevelGenerator, LevelCount>::advance()
{
	if (levels.empty())
	{
		return Progress::LevelError;
	}
	if (!levels.front().getPlayer().isAlive())
	{
		return Progress::Defeat;
	}
	if (levels.front().enemiesAlive()) return Progress::Playing;
	if (LevelCount > 0 && currentLevel >= LevelCount) return Progress::Victory;
	return nextLevel() ? Progress::NextLevel : Progress::LevelError;
}

template <class LevelGenerator, int LevelCount>
void Game<LevelGenerator, LevelCount>::beginTurn()
{
	if (levels.empty() || activeTurn) return;
	levels.front().beginTurn();
	activeTurn = true;
}

template <class LevelGenerator, int LevelCount>
void Game<LevelGenerator, LevelCount>::endTurn()
{
	if (levels.empty() || !activeTurn) return;
	levels.front().finishTurn();
	activeTurn = false;
}

template <class LevelGenerator, int LevelCount>
bool Game<LevelGenerator, LevelCount>::move(Command command)
{
	if (levels.empty() || !activeTurn) return false;
	int dx = 0;
	int dy = 0;
	if (command == Command::Up)
	{
		--dy;
	}
	else if (command == Command::Down)
	{
		++dy;
	}
	else if (command == Command::Left)
	{
		--dx;
	}
	else if (command == Command::Right)
	{
		++dx;
	}
	else return false;
	return levels.front().getController().move(dx, dy);
}

template <class LevelGenerator, int LevelCount>
bool Game<LevelGenerator, LevelCount>::useAbility(int index, int x, int y)
{
	if (levels.empty() || !activeTurn) return false;
	return levels.front().getController().useAbility(index, x, y);
}

template <class LevelGenerator, int LevelCount>
bool Game<LevelGenerator, LevelCount>::chooseInitialAbility(int index)
{
	return !levels.empty() && levels.front().getController().chooseAbility(index);
}

template <class LevelGenerator, int LevelCount>
bool Game<LevelGenerator, LevelCount>::learnOrUpgrade(int index)
{
	return !levels.empty() && levels.front().getController().learnOrUpgrade(index);
}

template <class LevelGenerator, int LevelCount>
bool Game<LevelGenerator, LevelCount>::hasUpgrades() const
{
	return !levels.empty() && levels.front().getPlayer().getUpgradePoints() > 0;
}

template <class LevelGenerator, int LevelCount>
bool Game<LevelGenerator, LevelCount>::skipUnavailableUpgrade()
{
	if (!hasUpgrades() || !difficulty.blocksUpgrades() ||
		levels.front().getPlayer().getAbilityCount() < Constants::AbilityCollection::PLAYER_ABILITY_COUNT) return false;
	levels.front().getPlayer().useUpgradePoint();
	return true;
}

template <class LevelGenerator, int LevelCount>
int Game<LevelGenerator, LevelCount>::getCurrentLevel() const { return currentLevel; }

template <class LevelGenerator, int LevelCount>
const char* Game<LevelGenerator, LevelCount>::getMode() const { return generator.getMode(); }

template <class LevelGenerator, int LevelCount>
const DifficultySettings& Game<LevelGenerator, LevelCount>::getDifficulty() const { return difficulty; }

template <class LevelGenerator, int LevelCount>
Level& Game<LevelGenerator, LevelCount>::getLevel() { return levels.front(); }

template <class LevelGenerator, int LevelCount>
const Level& Game<LevelGenerator, LevelCount>::getLevel() const { return levels.front(); }

template <class LevelGenerator, int LevelCount>
template <class TurnHandler, class ProgressHandler>
void Game<LevelGenerator, LevelCount>::run(TurnHandler processTurn, ProgressHandler reportProgress)
{
	while (true)
	{
		Progress progress = advance();
		if (progress != Progress::Playing)
		{
			reportProgress(progress);
			if (progress != Progress::NextLevel)
			{
				return;
			}
			continue;
		}
		if (!processTurn())
		{
			return;
		}
	}
}