#include "Application.h"

#include "AwesomeLibrary.h"
#include "GameList.h"


void Application::Run()
{

	int input = 0;

	while (isRunning)
	{

		isRunning = (input != KEY_ESC);

		switch (static_cast<GameList>(input))
		{
		case GameList::COUNTER:
			break;
		case GameList::TRIVIA:
			break;
		case GameList::DICTIONARY:
			break;
		default:
			break;
		}


		input = getKey();
	}
}