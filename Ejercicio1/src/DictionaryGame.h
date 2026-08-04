#pragma once

#include "IGame.h"

#include "Languages.h"
#include "WordDefinition.h"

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

	bool SetLanguage(Languages newLanguage);

	bool PlayerSetup();

	void PlayLoadingScreen();

	void PlayRound();

	void ShowScore();

	bool waitingForWord = true;

	int loadingAnimTime = 200;

	int points = 0;

	int rounds = 5;

	Languages language;

	WordDefinition word;
};