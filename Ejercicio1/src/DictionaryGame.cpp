#include "DictionaryGame.h"

#include "AwesomeLibrary.h"
#include "DevMode.h"

#include <algorithm>

static const int LEFT_BORDER_SPACE = 3;

static const int H_FRAME_SIZE = 80;
static const int V_FRAME_SIZE = 16;

DictionaryGame::DictionaryGame()
{
	clearScreen();
}

DictionaryGame::~DictionaryGame()
{

}

void DictionaryGame::Initialize()
{
	DrawGameBorder();
	points = 0;
}

void DictionaryGame::Run()
{
	while (!PlayerSetup());

	for (int i = 0; i < rounds; i++)
	{
		waitingForWord = true;

		word.Randomize(waitingForWord, LanguageCodeString(language));

		PlayLoadingScreen();
		DrawGameBorder();
		PlayRound();
	}

	ShowScore();
}

void DictionaryGame::Shutdown()
{

}

void DictionaryGame::DrawGameBorder()
{
	clearScreen();

	drawFrame(1, 1, H_FRAME_SIZE, V_FRAME_SIZE);
	DevMode::SetBorder();

	goToCoordinates(LEFT_BORDER_SPACE, 3);
	std::cout << "Game: Dictionary";
}

bool DictionaryGame::SetLanguage(Languages newLanguage)
{
	language = newLanguage;
	return true;
}

bool DictionaryGame::PlayerSetup()
{
	goToCoordinates(LEFT_BORDER_SPACE, 5);
	std::cout << "Choose language:";

	for (int i = 0; i < static_cast<int>(Languages::AMOUNT); i++)
	{
		goToCoordinates(LEFT_BORDER_SPACE, 6 + i);
		std::cout << (i + 1) << ". " << LanguageString(static_cast<Languages>(i));
	}

	int input = _getch();

	if (static_cast<char>(input) == 'z') DevMode::SetMode(false);
	if (static_cast<char>(input) == 'x') DevMode::SetMode(true);

	input -= static_cast<int>('0');

	if (input > 0 && input <= static_cast<int>(Languages::AMOUNT))
	{
		DrawGameBorder();

		if (SetLanguage(static_cast<Languages>(input - 1))) return true;
		else std::cerr << "Couldn't set language";
	}

	return false;
}

void DictionaryGame::PlayLoadingScreen()
{
	std::string loadStr = "Loading";

	DrawGameBorder();

	goToCoordinates((H_FRAME_SIZE / 2) - (loadStr.length() / 2) - 1, V_FRAME_SIZE / 2);
	std::cout << loadStr;

	while (waitingForWord)
	{
		for (int i = 0; i < 3; i++)
		{
			if (!waitingForWord) break;

			miliSleep(loadingAnimTime);
			goToCoordinates((H_FRAME_SIZE / 2) + (loadStr.length() / 2) + i, V_FRAME_SIZE / 2);
			std::cout << ".";
		}

		if (!waitingForWord) break;

		miliSleep(loadingAnimTime);
		goToCoordinates((H_FRAME_SIZE / 2) + (loadStr.length() / 2), V_FRAME_SIZE / 2);
		std::cout << "   ";
		miliSleep(loadingAnimTime);
	}
}

void DictionaryGame::PlayRound()
{
	goToCoordinates(LEFT_BORDER_SPACE, 5);
	std::cout << "Definition:";

	std::string definition = word.GetDefinition();

	size_t length = definition.length();

	size_t limit = (H_FRAME_SIZE - (2 * LEFT_BORDER_SPACE));

	goToCoordinates(LEFT_BORDER_SPACE, 7);
	if (length <= limit) std::cout << word.GetDefinition();
	else
	{
		std::cout << definition.substr(0, limit);
		goToCoordinates(LEFT_BORDER_SPACE, 8);
		std::cout << definition.substr(limit);
	}

	if (DevMode::IsDevMode())
	{
		goToCoordinates(LEFT_BORDER_SPACE, 12);
		std::cout << "DevMode: " << word.GetWord();
	}

	goToCoordinates(LEFT_BORDER_SPACE, 11);
	std::cout << "Answer: ";

	std::string input;

	std::cin >> input;

	std::transform(input.begin(), input.end(), input.begin(), [](unsigned char c)
		{
			return std::tolower(c);
		});

	goToCoordinates(LEFT_BORDER_SPACE, 13);
	if (input == word.GetWord())
	{
		setForegroundColor(Color::GREEN);
		std::cout << "Correct!";
		setForegroundColor(Color::WHITE);
		points++;
	}
	else
	{
		setForegroundColor(Color::RED);
		std::cout << "Wrong!";
		setForegroundColor(Color::WHITE);

		goToCoordinates(LEFT_BORDER_SPACE, 13);
		std::cout << "The word was: " << word.GetWord();
	}

	goToCoordinates(LEFT_BORDER_SPACE, V_FRAME_SIZE + 1);
	std::cout << "Any key to go next";
	getKey();
}

void DictionaryGame::ShowScore()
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