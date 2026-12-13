#include "CommandInput.h"
#include "Constants.h"
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <set>
#include <sstream>

CommandInput::CommandInput() : defaultControls(true)
{
	names = {"Up", "Down", "Left", "Right", "Ability", "EndTurn", "View", "Save", "Load", "Menu"};
	resetDefaultKeys();
}

void CommandInput::resetDefaultKeys()
{
	keys = {'w', 's', 'a', 'd', 'q', 'e', 'v', 'p', 'l', 'm'};
	defaultControls = true;
}

bool CommandInput::loadControls(const std::string& path)
{
	resetDefaultKeys();
	std::ifstream input(path);
	if (!input)
	{
		return false;
	}
	std::vector<char> proposed(keys.size(), 0);
	std::set<char> used;
	std::string line;
	int count = 0;
	while (std::getline(input, line))
	{
		if (line.empty())
		{
			continue;
		}
		std::istringstream parser(line);
		std::string name, key, extra;
		if (!(parser >> name >> key) || (parser >> extra) || key.size() != 1)
		{
			defaultControls = true;
			return false;
		}
		char symbol = static_cast<char>(std::tolower(static_cast<unsigned char>(key.at(0))));
		if (!std::isalnum(static_cast<unsigned char>(symbol)) || !used.insert(symbol).second)
		{
			defaultControls = true;
			return false;
		}
		int index = -1;
		for (std::size_t i = 0; i < names.size(); ++i)
			if (names.at(i) == name)
			{
				index = static_cast<int>(i);
			}
		if (index < 0 || proposed.at(index) != 0)
		{
			defaultControls = true;
			return false;
		}
		proposed.at(index) = symbol;
		++count;
	}
	if (count != static_cast<int>(keys.size()))
	{
		return false;
	}
	keys = proposed;
	defaultControls = false;
	return true;
}

bool CommandInput::usedDefaultControls() const { return defaultControls; }

char CommandInput::getKey(Command command) const
{
	int index = static_cast<int>(command);
	if (index < 0 || index >= static_cast<int>(keys.size()))
	{
		return '?';
	}
	return keys.at(index);
}

bool CommandInput::readText(std::string& value)
{
	return static_cast<bool>(std::getline(std::cin, value));
}

Command CommandInput::readCommand()
{
	std::string text;
	if (!readText(text))
	{
		return Command::EndOfInput;
	}
	std::istringstream parser(text);
	std::string value, extra;
	if (!(parser >> value) || (parser >> extra) || value.size() != 1)
	{
		return Command::Unknown;
	}
	char symbol = static_cast<char>(std::tolower(static_cast<unsigned char>(value.at(0))));
	for (std::size_t i = 0; i < keys.size(); ++i)
		if (keys.at(i) == symbol)
		{
			return static_cast<Command>(i);
		}
	return Command::Unknown;
}

bool CommandInput::readNumber(int& value)
{
	std::string text;
	if (!readText(text))
	{
		return false;
	}
	std::istringstream parser(text);
	int number;
	std::string extra;
	if (!(parser >> number) || (parser >> extra))
	{
		value = std::numeric_limits<int>::min();
		return true;
	}
	value = number;
	return true;
}

bool CommandInput::readCoordinates(int& x, int& y)
{
	std::string text;
	if (!readText(text))
	{
		return false;
	}
	std::istringstream parser(text);
	int a, b;
	std::string extra;
	if (!(parser >> a >> b) || (parser >> extra))
	{
		return false;
	}
	x = a;
	y = b;
	return true;
}

bool CommandInput::readPath(std::string& path)
{
	if (!readText(path) || path.empty() || path.size() > Constants::CommandInput::MAX_PATH_LENGTH)
	{
		return false;
	}
	return true;
}

std::string CommandInput::getCommandHelp() const
{
	std::string help;
	help += getKey(Command::Up);
	help += '/';
	help += getKey(Command::Left);
	help += '/';
	help += getKey(Command::Down);
	help += '/';
	help += getKey(Command::Right);
	help += " - move, ";
	help += getKey(Command::Ability);
	help += " - ability, ";
	help += getKey(Command::View);
	help += " - view, ";
	help += getKey(Command::EndTurn);
	help += " - end turn, ";
	help += getKey(Command::Save);
	help += " - save, ";
	help += getKey(Command::Load);
	help += " - load, ";
	help += getKey(Command::Menu);
	help += " - menu";
	return help;
}