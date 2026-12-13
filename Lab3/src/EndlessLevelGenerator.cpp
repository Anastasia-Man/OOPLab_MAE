#include "EndlessLevelGenerator.h"
const char* EndlessLevelGenerator::getMode() const { return "endless"; }
bool EndlessLevelGenerator::generate(int number, LevelData& data)
{
	return generator.generate(number, data);
}