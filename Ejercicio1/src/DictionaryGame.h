#pragma once

#include "IGame.h"

class DictionaryGame : public IGame
{
public:
	DictionaryGame();
	~DictionaryGame();

	void Initialize() override;
	void Run() override;
	void Shutdown() override;

private:

	virtual void DrawGameBorder() override;

};