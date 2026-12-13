#include "FixedLevelGenerator.h"
#include <fstream>
#include <string>
const char* FixedLevelGenerator::getMode() const { return "fixed"; }
bool FixedLevelGenerator::generate(int number, LevelData& data)
{
	if (number < 1)
	{
		return false;
	}
	std::ifstream input("levels/level" + std::to_string(number) + ".txt");
	LevelData loaded;
	if (!input || !loaded.load(input) || (input >> std::ws).peek() != std::char_traits<char>::eof())
	{
		return false;
	}
	data = loaded;
	return true;
}