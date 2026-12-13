#ifndef COMMAND_INPUT_H
#define COMMAND_INPUT_H
#include "Command.h"
#include <string>
#include <vector>
class CommandInput
{
private:
	std::vector<std::string> names;
	std::vector<char> keys;
	bool defaultControls;
	bool readText(std::string& value);
	void resetDefaultKeys();
public:
	CommandInput();
	bool loadControls(const std::string& path);
	bool usedDefaultControls() const;
	char getKey(Command command) const;
	std::string getCommandHelp() const;
	Command readCommand();
	bool readNumber(int& value);
	bool readCoordinates(int& x, int& y);
	bool readPath(std::string& path);
};
#endif