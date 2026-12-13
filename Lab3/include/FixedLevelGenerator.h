#ifndef FIXED_LEVEL_GENERATOR_H
#define FIXED_LEVEL_GENERATOR_H
#include "LevelData.h"
class FixedLevelGenerator
{
public:
	const char* getMode() const;
	bool generate(int number, LevelData& data);
};
#endif