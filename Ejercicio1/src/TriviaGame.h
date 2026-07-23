#pragma once

#include "IGame.h"

class TriviaGame : public IGame
{
public:
	TriviaGame();
	~TriviaGame();

	void Initialize() override;
	void Run() override;
	void Shutdown() override;

private:
	
	virtual void DrawGameBorder() override;

};
