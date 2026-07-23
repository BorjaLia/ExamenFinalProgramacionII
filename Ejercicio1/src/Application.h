#pragma once

#include <memory>
#include <vector>
#include <string>

#include "AwesomeLibrary.h"
#include "IGame.h"

enum class MenuOptions
{
	COUNTER = 0,
	TRIVIA = 1,
	DICTIONARY = 2,
	EXIT = 3,
	AMOUNT = 4

};

class Application
{
public:
	Application();
	~Application();

	void Run();

private:

	void ResetMenu();
	void DrawMenu();

	void SelectOption();

	void LoadNames();

	MenuOptions selectionBar = MenuOptions::COUNTER;

	std::vector<std::string> menuOptionsNames;

	Color defaultColor = Color::WHITE;
	Color selectionColor = Color::GREEN;

	bool isRunning = true;

	IGame* game = nullptr;
};