#pragma once

#include <memory>

#include "IGame.h"

class Application
{
public:
	Application();
	~Application();

	void Run();

private:

	bool isRunning = true;

	IGame* game;
};

Application::Application()
{
}

Application::~Application()
{
	if (game) delete game;
}