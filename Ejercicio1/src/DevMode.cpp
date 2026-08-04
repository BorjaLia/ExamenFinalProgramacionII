#include "DevMode.h"

#include "AwesomeLibrary.h"

bool DevMode::devMode = false;

void DevMode::SetMode(bool value)
{
	if (devMode == value) return;

	devMode = value;

	if (devMode)
	{
		goToCoordinates(2,1);
		setForegroundColor(Color::RED);
		std::cout << "O";
		setForegroundColor(Color::WHITE);
	}
	else
	{
		goToCoordinates(2,1);
		std::cout << (char)205;
	}
}

void DevMode::SetBorder()
{
	if (!devMode) return;

	goToCoordinates(2, 1);
	setForegroundColor(Color::RED);
	std::cout << "O";
	setForegroundColor(Color::WHITE);

}

DevMode::DevMode()
{
	devMode = false;
}

DevMode::~DevMode()
{
}