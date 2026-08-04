#include "TriviaGame.h"

#include "AwesomeLibrary.h"
#include "DevMode.h"

#include <iostream>
#include <fstream>
#include <algorithm>
#include <random>
#include <chrono>

static const int LEFT_BORDER_SPACE = 3;

static const int H_FRAME_SIZE = 80;
static const int V_FRAME_SIZE = 16;

TriviaGame::TriviaGame()
{
    clearScreen();
}

TriviaGame::~TriviaGame()
{
}

void TriviaGame::Initialize()
{
    DrawGameBorder();
    currentQuestion = 0;
}

void TriviaGame::Run()
{
    //if (TriviaQuestion::CreateQuestions()) return;

    while (!PlayerSetup());

    for (int i = 0; i < questions.size(); i++)
    {
        DrawGameBorder();
        PlayRound();
        currentQuestion++;
    }

    ShowScore();
}

void TriviaGame::Shutdown()
{
    questions.clear();
}

void TriviaGame::DrawGameBorder()
{
    clearScreen();

    drawFrame(1, 1, H_FRAME_SIZE, V_FRAME_SIZE);
    DevMode::SetBorder();

    goToCoordinates(LEFT_BORDER_SPACE, 3);
    std::cout << "Game: trivia";
}

bool TriviaGame::SetTheme(Themes newTheme)
{
    theme = newTheme;

    return LoadQuestions();
}

bool TriviaGame::PlayerSetup()
{
    goToCoordinates(LEFT_BORDER_SPACE, 5);
    std::cout << "Choose theme:";

    for (int i = 0; i < static_cast<int>(Themes::AMOUNT); i++)
    {
        goToCoordinates(LEFT_BORDER_SPACE, 6 + i);
        std::cout << (i + 1) << ". " << ThemeString(static_cast<Themes>(i));
    }

    int input = _getch();

    if (static_cast<char>(input) == 'z') DevMode::SetMode(false);
    if (static_cast<char>(input) == 'x') DevMode::SetMode(true);

    input -= static_cast<int>('0');

    if (input > 0 && input <= static_cast<int>(Themes::AMOUNT))
    {
        DrawGameBorder();

        if (SetTheme(static_cast<Themes>(input - 1))) return true;
        else std::cerr << "Couldn't set theme!";
    }

    return false;
}

bool TriviaGame::LoadQuestions()
{
    questions.clear();

    int questionIndex = 0;
    bool filesRemaining = true;

    while (filesRemaining)
    {
        std::string filepath = "questions/" + ThemeString(theme) + "/q_" + std::to_string(questionIndex) + ".what";

        std::ifstream file(filepath, std::ios::binary);

        if (file.is_open())
        {
            TriviaQuestion tempQuestion;

            if (tempQuestion.LoadFromBinary(file))
            {
                questions.push_back(tempQuestion);
            }
            else
            {
                std::cerr << "Failed to read binary data properly from " << filepath << "\n";
            }

            file.close();

            questionIndex++;
        }
        else
        {
            filesRemaining = false;
        }
    }

    if (questions.empty())
    {
        std::cerr << "No questions found for theme: " << ThemeString(theme) << "\n";
        return false;
    }

    unsigned seed = static_cast<unsigned>(std::chrono::system_clock::now().time_since_epoch().count());
    std::shuffle(questions.begin(), questions.end(), std::default_random_engine(seed));

    return true;
}

void TriviaGame::PlayRound()
{
    const TriviaQuestion& currentQ = questions[currentQuestion];
    
    goToCoordinates(LEFT_BORDER_SPACE, 5);
    std::cout << "Round " << (currentQuestion + 1);

    goToCoordinates(LEFT_BORDER_SPACE, 7);
    std::cout << currentQ.GetQuestion();

    std::vector<std::string> options;
    options.push_back(currentQ.GetCorrectAnswer());
    options.push_back(currentQ.GetWrongAnswer(0));
    options.push_back(currentQ.GetWrongAnswer(1));
    options.push_back(currentQ.GetWrongAnswer(2));

    unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
    std::shuffle(options.begin(), options.end(), std::default_random_engine(seed));

    for (int i = 0; i < options.size(); ++i)
    {
        goToCoordinates(LEFT_BORDER_SPACE, 9 + i);
        std::cout << (i + 1) << ". " << options[i];
    }

    int input = 0;
    do
    {
        goToCoordinates(LEFT_BORDER_SPACE, 10 + options.size());
        std::cout << "Answer: ";

        input = _getch();
        input -= static_cast<int>('0');

    } while (!(input > 0 && input <= options.size()));

    goToCoordinates(LEFT_BORDER_SPACE, 10 + options.size());
    std::cout << "         ";

    goToCoordinates(LEFT_BORDER_SPACE, 10 + options.size());
    if (options[input - 1] == currentQ.GetCorrectAnswer())
    {
        setForegroundColor(Color::GREEN);
        std::cout << "Correct!";
        setForegroundColor(Color::WHITE);
        points++;
    }
    else
    {
        setForegroundColor(Color::RED);
        std::cout << "Wrong!";
        setForegroundColor(Color::WHITE);
    }

    goToCoordinates(LEFT_BORDER_SPACE, V_FRAME_SIZE + 1);
    std::cout << "Any key to go next";
    getKey();
}

void TriviaGame::ShowScore()
{
    DrawGameBorder();

    goToCoordinates(LEFT_BORDER_SPACE, 7);
    std::cout << "Result:";
    goToCoordinates(LEFT_BORDER_SPACE, 8);
    std::cout << points << "/" << questions.size();

    goToCoordinates(LEFT_BORDER_SPACE, 10);
    std::cout << "Any key to exit";
    getKey();
}