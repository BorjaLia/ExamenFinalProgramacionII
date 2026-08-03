#pragma once

#include <string>
#include <fstream>

class TriviaQuestion
{
public:
    TriviaQuestion();
    ~TriviaQuestion() = default;

    bool LoadFromBinary(std::ifstream& file);
    bool SaveToBinary(std::ofstream& file) const;
    bool SaveToBinary(const std::string& filepath);

    void SetValues(const std::string& q, const std::string& correct,
        const std::string& w1, const std::string& w2, const std::string& w3);

    std::string GetQuestion() const;
    std::string GetCorrectAnswer() const;
    std::string GetWrongAnswer(int index) const;

    static bool CreateQuestions();

private:

    static const int WRONG_ANSWERS = 3;

    std::string question;
    std::string correctAnswer;
    std::string wrongAnswers[WRONG_ANSWERS];
};

