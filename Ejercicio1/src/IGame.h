#pragma once

class IGame
{
public:
	IGame();
	~IGame();

	virtual void Initialize() = 0;
	virtual void Run() = 0;

private:

};

IGame::IGame()
{
}

IGame::~IGame()
{
}