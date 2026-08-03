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

	bool PlayerSetup();

	void PlayRound();

	void ShowScore();

	Difficulty difficulty = Difficulty::EASY;

	int points = 0;

	int rounds = 5;

	int timePerNumber = 500; // miliseconds

	INumberSequencer* numberSequence = nullptr;
};