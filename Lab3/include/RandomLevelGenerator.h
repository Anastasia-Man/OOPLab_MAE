#ifndef RANDOM_LEVEL_GENERATOR_H
#define RANDOM_LEVEL_GENERATOR_H
#include "LevelData.h"
#include <random>
class RandomLevelGenerator
{
private:
	std::mt19937 generator;
public:
	RandomLevelGenerator();
	const char* getMode() const;
	bool generate(int number, LevelData& data);
};
#endif