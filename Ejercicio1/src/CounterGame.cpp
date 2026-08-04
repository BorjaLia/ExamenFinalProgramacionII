#include "CounterGame.h"

#include "DevMode.h"
#include "AwesomeLibrary.h"

#include <string>

static const int LEFT_BORDER_SPACE = 3;

static const int H_FRAME_SIZE = 28;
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
	while (!PlayerSetup());

	for (int i = 0; i < rounds; i++)
	{
		PlayRound();
		numberSequence->Reset();
	}

	ShowScore();
}

void CounterGame::Shutdown()
{
	if (numberSequence != nullptr) delete numberSequence;
	numberSequence = nullptr;
}

void CounterGame::DrawGameBorder()
{
	clearScreen();

	drawFrame(1, 1, H_FRAME_SIZE, V_FRAME_SIZE);
	DevMode::SetBorder();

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

bool CounterGame::PlayerSetup()
{
	goToCoordinates(LEFT_BORDER_SPACE, 5);
	std::cout << "Choose difficulty:";

	goToCoordinates(LEFT_BORDER_SPACE, 6);
	std::cout << "1. Easy";

	goToCoordinates(LEFT_BORDER_SPACE, 7);
	std::cout << "2. Hard";

	int input = _getch();

	if (static_cast<char>(input) == 'z') DevMode::SetMode(false);
	if (static_cast<char>(input) == 'x') DevMode::SetMode(true);

	input -= static_cast<int>('0');

	if (input == 1 || input == 2)
	{
		DrawGameBorder();

		goToCoordinates(LEFT_BORDER_SPACE, 5);
		std::cout << "Keep count!:";

		SetDifficulty(static_cast<Difficulty>(input - 1));

		return true;
	}

	return false;
}

void CounterGame::PlayRound()
{
	goToCoordinates(LEFT_BORDER_SPACE, 7);
	std::cout << "GetReady!    ";

	miliSleep(timePerNumber);

	goToCoordinates(LEFT_BORDER_SPACE, 7);
	std::cout << "           ";

	int temp = 0;

	while (numberSequence->GetCurrentLength() < numberSequence->GetMaxLength())
	{
		double currentNum = numberSequence->GetNextNumberAsDouble();

		goToCoordinates(LEFT_BORDER_SPACE, 7);
		std::cout << "           ";
		goToCoordinates(LEFT_BORDER_SPACE, 7);
		miliSleep(25);
		std::cout << ((currentNum > 0) ? "+" : "") << currentNum;
		miliSleep(timePerNumber);

		if (DevMode::IsDevMode())
		{
			temp++;
			goToCoordinates(LEFT_BORDER_SPACE, 12 + temp);
			std::cout << ((currentNum > 0) ? "+" : "") << currentNum << "\t:\t" << numberSequence->GetResultAsDouble();
		}
	}

	goToCoordinates(LEFT_BORDER_SPACE, 7);
	std::cout << "           ";

	goToCoordinates(LEFT_BORDER_SPACE, 7);
	std::cout << "What did it add up to?";
	goToCoordinates(LEFT_BORDER_SPACE, 8);
	std::cout << "I counted: ";

	std::string input;

	std::cin >> input;

	if (std::stod(input) == numberSequence->GetResultAsDouble()) points++;

	goToCoordinates(LEFT_BORDER_SPACE, 7);
	std::cout << "Next Round!           ";
	goToCoordinates(LEFT_BORDER_SPACE, 8);
	std::cout << "                  ";
	miliSleep(timePerNumber);
}

void CounterGame::ShowScore()
{
	DrawGameBorder();

	goToCoordinates(LEFT_BORDER_SPACE, 7);
	std::cout << "Result:";
	goToCoordinates(LEFT_BORDER_SPACE, 8);
	std::cout << points << "/" << rounds;

	goToCoordinates(LEFT_BORDER_SPACE, 10);
	std::cout << "Any key to exit";
	getKey();
}