#ifndef ENDLESS_LEVEL_GENERATOR_H
#define ENDLESS_LEVEL_GENERATOR_H
#include "LevelData.h"
#include "RandomLevelGenerator.h"
class EndlessLevelGenerator
{
private:
	RandomLevelGenerator generator;
public:
	const char* getMode() const;
	bool generate(int number, LevelData& data);
};
#endif