#ifndef RENDERER_H
#define RENDERER_H

#include "GameField.h"
#include "RobotFactory.h"
#include "DifficultySettings.h"
#include <string>
#include "AbilityCollection.h"

enum class ViewMode
{
	Normal,
	Enemies,
	Obstacles,
	Statuses
};

class Renderer
{
private:
	ViewMode viewMode;

	void printCell(char symbol, bool highlighted) const;

public:
	Renderer();
	void nextViewMode();
	int getViewMode() const;
	void restoreViewMode(int mode);
	const char* getViewModeName() const;
	void render(const GameField& field, const RobotFactory& factory) const;
	void renderRobotInfo(const Robot& robot) const;
	void showMessage(const std::string& message) const;
	void showMenu() const;
	void showDifficultyMenu() const;
	void showDifficulty(const DifficultySettings& difficulty) const;
	void showControls(const std::string& controls, int movement, int energy) const;
	void showAbilities(const Robot& robot) const;
	void showAbilityChoices(const AbilityCollection& abilities, const Robot& player, bool allowUpgrades = true) const;
	void showLevel(int number, const std::string& mode) const;
	void showPrompt(const std::string& text) const;
};

#endif