#pragma once

#include "IGame.h"

#include "NumberSequencer.h"

enum class Difficulty
{
	EASY,
	HARD
};

class CounterGame : public IGame
{
public:
	CounterGame();
	~CounterGame();

	void Initialize() override;
	void Run() override;
	void Shutdown() override;

private:

	void DrawGameBorder() override;

	void SetDifficulty(Difficulty newDifficulty);

	bool isRunning = true;

	Difficulty difficulty = Difficulty::EASY;

	int points = 0;

	int levels = 5;

	int timePerNumber = 150; // miliseconds

	INumberSequencer* numberSequence;
};