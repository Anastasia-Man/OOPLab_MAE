#include "Level.h"
#include "Constants.h"
#include <iostream>
#include <algorithm>
#include <array>

Level::Level(const LevelData& levelData, bool createObjects, const DifficultySettings& options)
	: data(levelData), difficulty(options), generator(std::random_device{}()), field(data.getWidth(), data.getHeight()),
	  player(Constants::Game::PLAYER_HEALTH, Constants::Game::PLAYER_ATTACK,
		Constants::Game::PLAYER_SPEED, Constants::Game::PLAYER_ENERGY,
		Constants::Game::PLAYER_EXPERIENCE_THRESHOLD, RobotTeam::Player),
	  ally(Constants::Game::ALLY_HEALTH, Constants::Game::ALLY_ATTACK,
		Constants::Game::ALLY_SPEED, Constants::Game::ALLY_ENERGY,
		Constants::Game::ALLY_EXPERIENCE_THRESHOLD, RobotTeam::Player),
	  factory(data.getFactoryX(), data.getFactoryY(), data.getSpawnInterval(),
		std::min(data.getEnemyRank() + difficulty.getEnemyRankBonus(), Constants::SavedRobot::MAX_RANK)),
	  playerController(player, field, abilities, difficulty), computerController(field),
	  factoryController(field, factory, enemies, abilities)
{
	if (createObjects)
	{
		initialize();
	}
}

void Level::initialize()
{
	for (int y = 0; y < data.getHeight(); ++y)
		for (int x = 0; x < data.getWidth(); ++x)
		{
			char symbol = data.getRows().at(y).at(x);
			if (symbol == '#')
			{
				field.setCellWalkable(x, y, false);
			}
			if (symbol == '2')
			{
				field.setCellMovementCost(x, y, 2);
			}
			if (symbol == '3')
			{
				field.setCellMovementCost(x, y, 3);
			}
		}
	factoryController.placeFactory();
	field.addRobot(&player, data.getPlayerX(), data.getPlayerY(), false);
	field.addRobot(&ally, data.getAllyX(), data.getAllyY(), false);
	for (const auto& position : data.getEnemies())
	{
		enemies.push_back(factory.createEnemy());
		Robot& enemy = enemies.back();
		field.addRobot(&enemy, position.first, position.second, false);
		abilities.assignEnemyAbility(enemy);
	}
	for (const auto& entry : data.getStatuses())
	{
		int x = std::get<0>(entry), y = std::get<1>(entry);
		field.addCellStatus(x, y, static_cast<StatusType>(std::get<2>(entry)));
	}
}

Robot& Level::getPlayer() { return player; }
const Robot& Level::getPlayer() const { return player; }
GameField& Level::getField() { return field; }
const GameField& Level::getField() const { return field; }
const RobotFactory& Level::getFactory() const { return factory; }
PlayerController& Level::getController() { return playerController; }
AbilityCollection& Level::getAbilities() { return abilities; }
const AbilityCollection& Level::getAbilities() const { return abilities; }
const LevelData& Level::getData() const { return data; }
bool Level::enemiesAlive() const { return field.countAliveRobots(RobotTeam::Enemy) > 0; }

void Level::beginTurn()
{
	if (difficulty.addsRandomStatus() && player.isAlive())
	{
		std::uniform_int_distribution<int> status(0, Constants::Difficulty::STATUS_TYPES - 1);
		player.addStatus(static_cast<StatusType>(status(generator)));
	}
	playerController.beginTurn();
}

void Level::finishTurn()
{
	if (ally.isAlive()) computerController.allyTurn(ally, player);
	computerController.enemyTurn(enemies, player);
	if (player.isAlive() && enemiesAlive()) factoryController.spawnEnemy();
	player.endTurn();
	ally.endTurn();
	for (Robot& enemy : enemies) enemy.endTurn();
	field.removeDeadRobots();
	player.restoreEnergy(Constants::Game::ENERGY_RESTORE_PER_TURN);
	ally.restoreEnergy(Constants::Game::ENERGY_RESTORE_PER_TURN);
	for (Robot& enemy : enemies) enemy.restoreEnergy(Constants::Game::ENERGY_RESTORE_PER_TURN);
}

void Level::copyPlayerProgress(const Level& previous)
{
	player.copyProgress(previous.player, difficulty.keepsStatuses());
	abilities.copyUpgrades(previous.abilities);
	for (std::size_t i = 0; i < previous.player.getAbilityCount(); ++i)
	{
		int index = previous.abilities.getPlayerAbilityIndex(previous.player.getAbility(i));
		if (index >= 0) player.addAbility(abilities.getPlayerAbility(index));
	}
}

void Level::save(std::ostream& output) const
{
	data.save(output);
	field.save(output);
	output << factory.getTurnsUntilSpawn() << '\n';
	player.save(output);
	const RobotPosition* position = field.getRobotPosition(&player);
	output << position->getX() << ' ' << position->getY() << '\n';
	output << player.getAbilityCount();
	for (std::size_t i = 0; i < player.getAbilityCount(); ++i)
		output << ' ' << abilities.getPlayerAbilityIndex(player.getAbility(i));
	output << '\n';
	for (int i = 0; i < Constants::AbilityCollection::PLAYER_ABILITY_COUNT; ++i) output << abilities.getUpgradeCount(i) << ' ';
	output << '\n';
	ally.save(output);
	position = field.getRobotPosition(&ally);
	output << (position ? position->getX() : -1) << ' ' << (position ? position->getY() : -1) << '\n';
	int count = 0;
	for (const Robot& enemy : enemies)
		if (enemy.isAlive()) ++count;
	output << count << '\n';
	for (const Robot& enemy : enemies)
	{
		if (!enemy.isAlive()) continue;
		enemy.save(output);
		position = field.getRobotPosition(&enemy);
		output << position->getX() << ' ' << position->getY() << ' '
			<< abilities.getEnemyAbilityType(enemy) << '\n';
	}
	output << playerController.getMovementLeft() << ' ' << (playerController.hasUsedAbility() ? 1 : 0) << '\n';
}

bool Level::restoreRobot(Robot& robot, std::istream& input, bool required)
{
	if (!robot.load(input)) return false;
	int x, y;
	if (!(input >> x >> y)) return false;
	if (!robot.isAlive()) return !required && x == -1 && y == -1;
	return field.addRobot(&robot, x, y, false);
}

bool Level::load(std::istream& input, bool hasAbilityFlag)
{
	if (!field.load(input)) return false;
	for (int y = 0; y < data.getHeight(); ++y)
		for (int x = 0; x < data.getWidth(); ++x)
		{
			bool blocked = data.getRows().at(y).at(x) == '#' || factory.occupiesCell(x, y);
			if (field.getCell(x, y).isWalkable() == blocked) return false;
		}
	int turns;
	if (!(input >> turns) || !factory.restoreTimer(turns)) return false;
	if (!restoreRobot(player, input, true)) return false;
	int abilitiesCount;
	if (!(input >> abilitiesCount) || abilitiesCount < 1 || abilitiesCount > Constants::AbilityCollection::PLAYER_ABILITY_COUNT) return false;
	std::array<bool, Constants::AbilityCollection::PLAYER_ABILITY_COUNT> selected{};
	for (int i = 0; i < abilitiesCount; ++i)
	{
		int index;
		if (!(input >> index) || index < 0 || index >= Constants::AbilityCollection::PLAYER_ABILITY_COUNT || selected.at(index)) return false;
		selected.at(index) = true;
		player.addAbility(abilities.getPlayerAbility(index));
	}
	for (int i = 0; i < Constants::AbilityCollection::PLAYER_ABILITY_COUNT; ++i)
	{
		int upgrades;
		if (!(input >> upgrades) || (upgrades > 0 && !selected.at(i)) ||
			!abilities.restoreUpgrades(i, upgrades)) return false;
	}
	if (!restoreRobot(ally, input, false)) return false;
	int enemyCount;
	if (!(input >> enemyCount) || enemyCount < 0 || enemyCount > Constants::SaveManager::MAX_ENEMIES) return false;
	for (int i = 0; i < enemyCount; ++i)
	{
		enemies.push_back(factory.createEnemy());
		Robot& enemy = enemies.back();
		if (!enemy.load(input)) return false;
		int x, y, type;
		if (!(input >> x >> y >> type) || !field.addRobot(&enemy, x, y, false) ||
			!abilities.assignEnemyAbility(enemy, type)) return false;
	}
	int remainingMovement;
	if (!(input >> remainingMovement) || !playerController.restoreMovement(remainingMovement)) return false;
	if (hasAbilityFlag)
	{
		int usedAbility;
		if (!(input >> usedAbility) || (usedAbility != 0 && usedAbility != 1) ||
			!playerController.restoreAbilityUse(usedAbility != 0)) return false;
	}
	return true;
}