#ifndef DIFFICULTY_SETTINGS_H
#define DIFFICULTY_SETTINGS_H

class DifficultySettings
{
private:
	int difficulty;
	int modifiers;
public:
	DifficultySettings();
	bool choose(int value);
	bool restore(int value, int mask);
	int getDifficulty() const;
	int getModifiers() const;
	int getEnemyRankBonus() const;
	const char* getName() const;
	bool limitsAbility() const;
	bool addsRandomStatus() const;
	bool keepsStatuses() const;
	bool blocksUpgrades() const;
};

#endif