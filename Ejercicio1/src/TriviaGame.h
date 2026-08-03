#pragma once

#include "IGame.h"

#include "Themes.h"
#include "TriviaQuestion.h"

#include <vector>
#include <string>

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

	bool SetTheme(Themes newTheme);

	bool PlayerSetup();

	bool LoadQuestions();

	void PlayRound();

	void ShowScore();


	int points = 0;

	int currentQuestion = 0;

	Themes theme;

	std::vector<TriviaQuestion> questions;
};
