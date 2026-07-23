#include "CounterGame.h"

#include "AwesomeLibrary.h"

static const int LEFT_BORDER_SPACE = 3;

static const int H_FRAME_SIZE = 25;
static const int V_FRAME_SIZE = 10;

CounterGame::CounterGame()
{
	clearScreen();
}

CounterGame::~CounterGame()
{
}

void CounterGame::Initialize()
{
	DrawGameBorder();
}

void CounterGame::Run()
{
	while (isRunning)
	{
		miliSleep(3500);
		isRunning = false;
	}
}

void CounterGame::Shutdown()
{
	if (numberSequence != nullptr) delete numberSequence;
}

void CounterGame::DrawGameBorder()
{
	clearScreen();

	drawFrame(1, 1, H_FRAME_SIZE, V_FRAME_SIZE);

	goToCoordinates(LEFT_BORDER_SPACE, 3);
	std::cout << "Game: Counter";
}

void CounterGame::SetDifficulty(Difficulty newDifficulty)
{
	difficulty = newDifficulty;

	switch (difficulty)
	{
	case Difficulty::EASY:
	{
		numberSequence = new NumberSequencer<int>();
		break;
	}
	case Difficulty::HARD:
	{
		numberSequence = new NumberSequencer<float>();
		break;
	}
	default:
		break;
	}
}