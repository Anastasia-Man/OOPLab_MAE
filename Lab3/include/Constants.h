#ifndef GAME_CONSTANTS_H
#define GAME_CONSTANTS_H

namespace Constants
{
	namespace AbilityCollection
	{
		const int HEAL_CHOICE = 0;
		const int TELEPORT_CHOICE = 1;
		const int PLAYER_ABILITY_COUNT = 4;
		const int PLAYER_AREA_ATTACK = 0;
		const int PLAYER_RANGED_ATTACK = 1;
		const int PLAYER_HEALING = 2;
		const int PLAYER_TELEPORT = 3;
		const int MAX_UPGRADES = 100;
	}

	namespace AreaAttack
	{
		const int ENERGY_COST = 15;
		const int INITIAL_RADIUS = 1;
		const int RADIUS_INCREASE = 1;
	}

	namespace Burning
	{
		const int DAMAGE_PER_TURN = 5;
		const int DEFAULT_DURATION = 3;
		const int MIN_DURATION = 1;
	}

	namespace Cell
	{
		const int MIN_MOVEMENT_COST = 1;
		const int MAX_MOVEMENT_COST = 3;
		const int MAX_STATUSES = 2;
	}

	namespace ComputerController
	{
		const int FIRST_ABILITY = 0;
		const int TELEPORT_MIN_DISTANCE = 2;
		const int TELEPORT_RADIUS = 5;
		const int DIRECTION_COUNT = 2;
		const int HORIZONTAL_DIRECTION = 0;
		const int VERTICAL_DIRECTION = 1;
	}

	namespace FactoryController
	{
		const int SPAWN_MARGIN = 1;
	}

	namespace Game
	{
		const int PLAYER_HEALTH = 100;
		const int PLAYER_ATTACK = 20;
		const int PLAYER_SPEED = 5;
		const int PLAYER_ENERGY = 50;
		const int PLAYER_EXPERIENCE_THRESHOLD = 100;

		const int ALLY_HEALTH = 80;
		const int ALLY_ATTACK = 15;
		const int ALLY_SPEED = 4;
		const int ALLY_ENERGY = 40;
		const int ALLY_EXPERIENCE_THRESHOLD = 100;

		const int ENERGY_RESTORE_PER_TURN = 10;
	}

	namespace GameField
	{
		const int MIN_FIELD_SIZE = 3;
		const int MAX_FIELD_SIZE = 20;
		const int MOVE_DISTANCE = 1;
		const int STATUS_NONE_PERCENT = 70;
		const int STATUS_ONE_PERCENT = 95;
		const int PERCENT_MAX = 99;
		const int STATUS_TYPES = 4;
	}

	namespace Healing
	{
		const int ENERGY_COST = 15;
		const int INITIAL_HEALING = 30;
		const int HEALING_INCREASE = 10;
	}

	namespace PlayerController
	{
		const int EXPERIENCE_FOR_KILL = 50;
	}

	namespace RangedAttack
	{
		const int ENERGY_COST = 20;
		const int ATTACK_RADIUS = 3;
		const int INITIAL_DAMAGE = 25;
		const int DAMAGE_INCREASE = 5;
	}

	namespace Renderer
	{
		const int MEDIUM_MOVEMENT_COST = 2;
		const int HIGH_MOVEMENT_COST = 3;
		const int MODE_COUNT = 4;
	}

	namespace Robot
	{
		const int MIN_HEALTH = 1;
		const int MIN_SPEED = 1;
		const int MIN_ENERGY = 1;
		const int MIN_EXPERIENCE_TO_RANK = 1;
		const int START_RANK = 1;
		const int ATTACK_ENERGY_COST = 10;
		const int HEAL_ENERGY_COST = 5;
		const int RANK_HEALTH_BONUS = 20;
		const int RANK_ATTACK_BONUS = 5;
		const int RANK_ENERGY_BONUS = 10;
		const int DEFAULT_SHIELD = 20;
		const int STATUS_APPLICATION_AMOUNT = 1;
	}

	namespace RobotFactory
	{
		const int MIN_SPAWN_INTERVAL = 1;
		const int ENEMY_HEALTH = 80;
		const int ENEMY_ATTACK = 15;
		const int ENEMY_SPEED = 3;
		const int ENEMY_ENERGY = 40;
		const int ENEMY_EXPERIENCE_THRESHOLD = 100;
		const int SIZE = 2;
	}

	namespace Teleport
	{
		const int TELEPORT_RADIUS = 5;
		const int INITIAL_ENERGY_COST = 30;
		const int ENERGY_COST_REDUCTION = 5;
		const int MIN_ENERGY_COST = 5;
	}

	namespace LevelData
	{
		const int DEFAULT_FIELD_SIZE = 10;
		const int DEFAULT_PLAYER_X = 1;
		const int DEFAULT_PLAYER_Y = 1;
		const int DEFAULT_ALLY_X = 2;
		const int DEFAULT_ALLY_Y = 2;
		const int DEFAULT_FACTORY_X = 6;
		const int DEFAULT_FACTORY_Y = 2;
		const int DEFAULT_SPAWN_INTERVAL = 4;
		const int DEFAULT_ENEMY_RANK = 1;
		const int DEFAULT_ENEMY_X = 8;
		const int DEFAULT_ENEMY_Y = 8;
		const int MIN_FIELD_SIZE = 5;
		const int MAX_FIELD_SIZE = 20;
		const int FACTORY_SIZE = 2;
		const int MAX_ENEMIES = 40;
		const int MAX_STATUSES_PER_CELL = 2;
		const int MAX_SPAWN_INTERVAL = 1000;
	}

	namespace SavedRobot
	{
		const int MAX_HEALTH = 1000000;
		const int MAX_ATTACK = 1000000;
		const int MAX_SPEED = 1000;
		const int MAX_ENERGY = 1000000;
		const int MAX_EXPERIENCE = 1000000;
		const int MAX_RANK = 1000;
		const int MAX_UPGRADE_POINTS = 1000;
		const int MAX_STATUS_TURNS = 10000;
		const int MAX_SHIELD = 1000000;
	}

	namespace CommandInput
	{
		const int MAX_PATH_LENGTH = 200;
	}

	namespace SaveManager
	{
		const int VIEW_MODES = 4;
		const int MAX_ENEMIES = 200;
	}

	namespace Menu
	{
		const int FIXED_LEVELS = 1;
		const int RANDOM_LEVELS = 2;
		const int ENDLESS_MODE = 3;
		const int LOAD_GAME = 4;
		const int EXIT = 5;
	}

	namespace GameLoop
	{
		const int FIXED_LEVELS = 3;
		const int RANDOM_LEVELS = 3;
		const int ENDLESS_LEVELS = 0;
		const int MAX_LEVEL_NUMBER = 2147483647;
	}

	namespace Difficulty
	{
		const int EASY = 1;
		const int NORMAL = 2;
		const int HARD = 3;
		const int VERY_HARD = 4;
		const int ABILITY_LIMIT = 1;
		const int KEEP_STATUSES = 2;
		const int NO_UPGRADES = 4;
		const int RANDOM_STATUS = 8;
		const int ALL_MODIFIERS = 15;
		const int STATUS_TYPES = 4;
	}

	namespace RandomLevel
	{
		const int START_SIZE = 10;
		const int FIELD_GROW_INTERVAL = 4;
		const int MAX_FIELD_SIZE = 20;
		const int MIN_SPAWN_INTERVAL = 2;
		const int INITIAL_SPAWN_INTERVAL = 6;
		const int MAX_INITIAL_ENEMIES = 12;
		const int MAX_OBSTACLE_CHANCE = 25;
		const int BASE_OBSTACLE_CHANCE = 7;

		const int BASE_ONE_STATUS_CHANCE = 24;
		const int MAX_TWO_STATUS_CHANCE = 25;
		const int BASE_TWO_STATUS_CHANCE = 4;
		const int MEDIUM_COST_CHANCE = 18;
		const int HIGH_COST_CHANCE = 23;
		const int PERCENT_MAX = 99;
		const int STATUS_RANK_LIMIT = 30;
		const int STATUS_GROWTH = 2;
		const int FACTORY_RIGHT_MARGIN = 4;
		const int SAFE_START_RADIUS = 2;
		const int DIFFICULTY_INTERVAL = 2;
	}

}

#endif