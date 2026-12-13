#ifndef GAME_COMMAND_H
#define GAME_COMMAND_H
enum class Command
{
	Up,
	Down,
	Left,
	Right,
	Ability,
	EndTurn,
	View,
	Save,
	Load,
	Menu,
	Unknown,
	EndOfInput
};
#endif