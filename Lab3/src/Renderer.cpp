#include "Constants.h"
#include "Renderer.h"
#include <iostream>

Renderer::Renderer() : viewMode(ViewMode::Normal) {}

void Renderer::nextViewMode()
{
	int next = (static_cast<int>(viewMode) + 1) % Constants::Renderer::MODE_COUNT;
	viewMode = static_cast<ViewMode>(next);
}

const char* Renderer::getViewModeName() const
{
	switch (viewMode)
	{
	case ViewMode::Normal: return "Normal";
	case ViewMode::Enemies: return "Enemies";
	case ViewMode::Obstacles: return "Obstacles";
	case ViewMode::Statuses: return "Statuses";
	default: return "Unknown";
	}
}

void Renderer::printCell(char symbol, bool highlighted) const
{
	if (!highlighted)
	{
		std::cout << symbol << ' ';
		return;
	}

	const char* color = "\033[0m";
	switch (viewMode)
	{
	case ViewMode::Enemies: color = "\033[1;31m"; break;
	case ViewMode::Obstacles: color = "\033[1;33m"; break;
	case ViewMode::Statuses: color = "\033[1;35m"; break;
	default: break;
	}
	std::cout << color << symbol << ' ' << "\033[0m";
}

void Renderer::render(const GameField& field, const RobotFactory& factory) const
{
	std::cout << "\nField (view: " << getViewModeName() << "):\n   ";
	for (int x = 0; x < field.getWidth(); ++x)
		std::cout << x << ' ';
	std::cout << '\n';

	for (int y = 0; y < field.getHeight(); ++y)
	{
		std::cout << y << "  ";
		for (int x = 0; x < field.getWidth(); ++x)
		{
			const Robot* robot = field.getRobotAt(x, y);
			const Cell& cell = field.getCell(x, y);
			bool obstacle = !cell.isWalkable() || factory.occupiesCell(x, y);
			bool statusCell = cell.getStatusCount() > 0;
			bool enemy = robot != nullptr && robot->getTeam() == RobotTeam::Enemy;

			char symbol = '.';
			if (!cell.isWalkable())
			{
				symbol = '#';
			}
			else if (statusCell)
			{
				symbol = '?';
			}
			else if (cell.getMovementCost() == Constants::Renderer::MEDIUM_MOVEMENT_COST)
			{
				symbol = '~';
			}
			else if (cell.getMovementCost() == Constants::Renderer::HIGH_MOVEMENT_COST)
			{
				symbol = '^';
			}
			if (factory.occupiesCell(x, y))
			{
				symbol = 'F';
			}
			if (robot != nullptr)
				symbol = robot->getTeam() == RobotTeam::Player ? 'P' : 'E';

			bool highlightEnemy = viewMode == ViewMode::Enemies && enemy;
			bool highlightObstacle = viewMode == ViewMode::Obstacles && obstacle;
			bool highlightStatus = viewMode == ViewMode::Statuses && statusCell;
			printCell(symbol, highlightEnemy || highlightObstacle || highlightStatus);
		}
		std::cout << '\n';
	}

	std::cout << "P - player team, E - enemy, F - factory, # - wall, "
		<< "? - status, ~ - cost 2, ^ - cost 3\n";
	if (viewMode == ViewMode::Enemies)
		std::cout << "Enemies highlighted in red.\n";
	else if (viewMode == ViewMode::Obstacles)
		std::cout << "Obstacles highlighted in yellow.\n";
	else if (viewMode == ViewMode::Statuses)
		std::cout << "Status cells highlighted in magenta.\n";
}

void Renderer::renderRobotInfo(const Robot& robot) const
{
	std::cout << "Health: " << robot.getHealth() << '/' << robot.getMaxHealth()
		<< " | Attack: " << robot.getAttack()
		<< " | Speed: " << robot.getSpeed()
		<< " | Energy: " << robot.getEnergy() << '/' << robot.getMaxEnergy()
		<< " | Rank: " << robot.getRank()
		<< " | Experience: " << robot.getExperience() << '/'
		<< robot.getExperienceToNextRank();
	for (const IStatus* status : robot.getActiveStatuses())
		std::cout << " | " << status->getName() << ": " << status->getAmount();
	std::cout << '\n';
}


void Renderer::showMessage(const std::string& message) const
{
	std::cout << message << '\n';
}

void Renderer::showMenu() const
{
	std::cout << "\n1 - Fixed levels\n2 - Random levels\n3 - Endless mode\n"
		<< "4 - Load game\n5 - Exit\nChoice: ";
}

void Renderer::showDifficultyMenu() const
{
	std::cout << "Choose difficulty:\n1 - Easy (no modifiers)\n"
		<< "2 - Normal (one random modifier)\n"
		<< "3 - Hard (two random modifiers)\n"
		<< "4 - Very hard (three random modifiers)\nChoice: ";
}

void Renderer::showDifficulty(const DifficultySettings& difficulty) const
{
	std::cout << "Difficulty: " << difficulty.getName()
		<< " | Enemy rank bonus: +" << difficulty.getEnemyRankBonus() << '\n';
	if (difficulty.getModifiers() == 0)
	{
		std::cout << "Modifiers: none\n";
		return;
	}
	std::cout << "Modifiers:";
	if (difficulty.limitsAbility())
	{
		std::cout << " one ability use per turn;";
	}
	if (difficulty.addsRandomStatus()) std::cout << " random status each turn;";
	if (difficulty.keepsStatuses()) std::cout << " statuses stay on next level;";
	if (difficulty.blocksUpgrades()) std::cout << " ability upgrades disabled;";
	std::cout << '\n';
}

void Renderer::showControls(const std::string& controls, int movement, int energy) const
{
	std::cout << "Movement: " << movement << " | Energy: " << energy << '\n'
		<< controls << ": ";
}

void Renderer::showAbilities(const Robot& robot) const
{
	for (std::size_t i = 0; i < robot.getAbilityCount(); ++i)
		std::cout << i + 1 << " - " << robot.getAbility(i)->getName() << '\n';
	std::cout << "Ability number: ";
}

void Renderer::showAbilityChoices(const AbilityCollection& abilities, const Robot& player, bool allowUpgrades) const
{
	for (int i = 0; i < Constants::AbilityCollection::PLAYER_ABILITY_COUNT; ++i)
	{
		const IAbility* ability = abilities.getPlayerAbility(i);
		std::cout << i + 1 << " - " << ability->getName()
			<< (player.hasAbility(ability) ? (allowUpgrades ? " (upgrade)" : " (unavailable)") : " (learn)") << '\n';
	}
	std::cout << "Ability number: ";
}

void Renderer::showLevel(int number, const std::string& mode) const
{
	std::cout << "\nLevel " << number << " (" << mode << ")\n";
}

void Renderer::showPrompt(const std::string& text) const
{
	std::cout << text;
}

int Renderer::getViewMode() const { return static_cast<int>(viewMode); }
void Renderer::restoreViewMode(int mode)
{
	if (mode >= 0 && mode < Constants::Renderer::MODE_COUNT)
		viewMode = static_cast<ViewMode>(mode);
}