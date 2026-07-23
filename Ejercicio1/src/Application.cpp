#include "Application.h"

#include "CounterGame.h"
#include "TriviaGame.h"
#include "DictionaryGame.h"

static const int LEFT_BORDER_SPACE = 3;
static const int RIGHT_FRAME_SIZE = 25;
static const int OPTIONS_START_HEIGHT = 5;

static int BOTTOM_BORDER_LIMIT = 0;


MenuOptions operator--(MenuOptions& s, int)
{
	if (s == MenuOptions::EXIT) s = MenuOptions::COUNTER;
	else s = static_cast<MenuOptions>(static_cast<int>(s) + 1);

	return s;
}

MenuOptions operator++(MenuOptions& s, int)
{
	if (s == MenuOptions::COUNTER) s = MenuOptions::EXIT;
	else s = static_cast<MenuOptions>(static_cast<int>(s) - 1);

	return s;
}

enum class InputOptions
{
	NONE = 0,
	UP = KEY_UP,
	DOWN = KEY_DOWN,
	CONFIRM = KEY_ENTER,
	AMOUNT = 4
};

Application::Application()
{
	std::srand(static_cast<unsigned int>(std::time(nullptr)));

	setForegroundColor(defaultColor);

	hideCursor();

	LoadNames();

	ResetMenu();
}

Application::~Application()
{
	if (game) delete game;
	game = nullptr;
}

void Application::Run()
{
	int input = 0;
	InputOptions selectedInput = InputOptions::NONE;

	while (isRunning)
	{
		if (input == static_cast<int>(InputOptions::UP) || input == static_cast<int>(InputOptions::DOWN) || input == static_cast<int>(InputOptions::CONFIRM)) selectedInput = static_cast<InputOptions>(input);
		else selectedInput = InputOptions::NONE;

		switch (selectedInput)
		{

		case InputOptions::UP:
		{
			selectionBar++;
			break;
		}
		case InputOptions::DOWN:
		{
			selectionBar--;

			break;
		}
		case InputOptions::CONFIRM:
		{
			SelectOption();
			break;
		}
		default:
			break;
		}

		DrawMenu();

		if (isRunning) input = getKey();
	}
}

void Application::ResetMenu()
{
	clearScreen();

	BOTTOM_BORDER_LIMIT = OPTIONS_START_HEIGHT + static_cast<int>(MenuOptions::AMOUNT) + 1;

	drawFrame(1, 1, RIGHT_FRAME_SIZE, BOTTOM_BORDER_LIMIT);

	goToCoordinates(LEFT_BORDER_SPACE, 3);
	std::cout << "Game Selector";

	goToCoordinates(LEFT_BORDER_SPACE, BOTTOM_BORDER_LIMIT + 1);
	std::cout << "Up & Down arrows to select";
	goToCoordinates(LEFT_BORDER_SPACE, BOTTOM_BORDER_LIMIT + 2);
	std::cout << "Enter To confirm";

}

void Application::DrawMenu()
{


	if (menuOptionsNames.size() != static_cast<int>(MenuOptions::AMOUNT)) std::cerr << "Names and options dont align!";

	for (int i = 0; i < static_cast<int>(MenuOptions::AMOUNT); i++)
	{
		goToCoordinates(LEFT_BORDER_SPACE, OPTIONS_START_HEIGHT + i);
		if (static_cast<int>(selectionBar) == i)
		{
			setForegroundColor(selectionColor);
			std::cout << "->";
		}
		std::cout << menuOptionsNames[i] << "          ";
		setForegroundColor(defaultColor);
	}

	goToCoordinates(LEFT_BORDER_SPACE, 2 * BOTTOM_BORDER_LIMIT);
}

void Application::SelectOption()
{
	switch (selectionBar)
	{
	case MenuOptions::COUNTER:
	{
		game = new CounterGame();
		break;
	}
	case MenuOptions::TRIVIA:
	{
		game = new TriviaGame();
		break;
	}
	case MenuOptions::DICTIONARY:
	{
		game = new DictionaryGame();
		break;
	}
	case MenuOptions::EXIT:
	{
		isRunning = false;
		return;
		break;
	}
	default:
		break;
	}

	if (game)
	{
		game->Initialize();
		game->Run();
		game->Shutdown();
		
		delete game;
		game = nullptr;
	}

	ResetMenu();
}

void Application::LoadNames()
{
	menuOptionsNames.push_back("Counter");
	menuOptionsNames.push_back("Trivia");
	menuOptionsNames.push_back("Dictionary");
	menuOptionsNames.push_back("Exit");
}
