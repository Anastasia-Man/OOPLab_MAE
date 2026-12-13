#include "DifficultySettings.h"
#include "Constants.h"
#include <algorithm>
#include <random>
#include <vector>

DifficultySettings::DifficultySettings()
	: difficulty(Constants::Difficulty::EASY), modifiers(0) {}

bool DifficultySettings::restore(int value, int mask)
{
	if (value < Constants::Difficulty::EASY || value > Constants::Difficulty::VERY_HARD ||
		mask < 0 || mask > Constants::Difficulty::ALL_MODIFIERS) return false;
	int count = 0;
	for (int bit = 1; bit <= Constants::Difficulty::RANDOM_STATUS; bit *= 2)
		if ((mask & bit) != 0)
		{
			++count;
		}
	if (count != value - Constants::Difficulty::EASY)
	{
		return false;
	}
	difficulty = value;
	modifiers = mask;
	return true;
}

bool DifficultySettings::choose(int value)
{
	if (value < Constants::Difficulty::EASY || value > Constants::Difficulty::VERY_HARD)
	{
		return false;
	}
	std::vector<int> choices = {
		Constants::Difficulty::ABILITY_LIMIT,
		Constants::Difficulty::RANDOM_STATUS,
		Constants::Difficulty::KEEP_STATUSES,
		Constants::Difficulty::NO_UPGRADES
	};
	std::mt19937 generator(std::random_device{}());
	std::shuffle(choices.begin(), choices.end(), generator);
	int mask = 0;
	for (int i = 0; i < value - Constants::Difficulty::EASY; ++i)
		mask |= choices.at(i);
	return restore(value, mask);
}

int DifficultySettings::getDifficulty() const { return difficulty; }
int DifficultySettings::getModifiers() const { return modifiers; }
int DifficultySettings::getEnemyRankBonus() const { return difficulty - Constants::Difficulty::EASY; }

const char* DifficultySettings::getName() const
{
	switch (difficulty)
	{
	case Constants::Difficulty::EASY: return "Easy";
	case Constants::Difficulty::NORMAL: return "Normal";
	case Constants::Difficulty::HARD: return "Hard";
	case Constants::Difficulty::VERY_HARD: return "Very hard";
	default: return "Unknown";
	}
}

bool DifficultySettings::limitsAbility() const { return (modifiers & Constants::Difficulty::ABILITY_LIMIT) != 0; }
bool DifficultySettings::addsRandomStatus() const { return (modifiers & Constants::Difficulty::RANDOM_STATUS) != 0; }
bool DifficultySettings::keepsStatuses() const { return (modifiers & Constants::Difficulty::KEEP_STATUSES) != 0; }
bool DifficultySettings::blocksUpgrades() const { return (modifiers & Constants::Difficulty::NO_UPGRADES) != 0; }