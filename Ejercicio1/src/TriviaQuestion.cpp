#include "TriviaQuestion.h"

#include "Themes.h"
#include "AwesomeLibrary.h"

#include <cstring>

TriviaQuestion::TriviaQuestion()
{
}

bool TriviaQuestion::LoadFromBinary(std::ifstream& file)
{
	auto readString = [&file]() -> std::string
		{
			size_t length = 0;
			file.read(reinterpret_cast<char*>(&length), sizeof(size_t));

			if (length == 0) return "";

			std::string str(length, '\0');
			file.read(&str[0], length);
			return str;
		};

	question = readString();
	correctAnswer = readString();

	for (int i = 0; i < WRONG_ANSWERS; ++i)
	{
		wrongAnswers[i] = readString();
	}

	return file.good();
}

bool TriviaQuestion::SaveToBinary(std::ofstream& file) const
{
	auto writeString = [&file](const std::string& str)
		{
			size_t length = str.size();
			file.write(reinterpret_cast<const char*>(&length), sizeof(size_t));
			file.write(str.c_str(), length);
		};

	writeString(question);
	writeString(correctAnswer);

	for (int i = 0; i < WRONG_ANSWERS; ++i)
	{
		writeString(wrongAnswers[i]);
	}

	return file.good();
}

bool TriviaQuestion::SaveToBinary(const std::string& filepath)
{
	try
	{
		std::ofstream file(filepath, std::ios::binary);

		if (!file.is_open()) throw std::runtime_error("Could not open file: " + filepath);

		auto writeString = [&file](const std::string& str)
			{
				size_t length = str.size();
				file.write(reinterpret_cast<const char*>(&length), sizeof(size_t));
				file.write(str.c_str(), length);
			};

		writeString(question);
		writeString(correctAnswer);

		for (int i = 0; i < WRONG_ANSWERS; ++i)
		{
			writeString(wrongAnswers[i]);
		}

		file.close();

		if (file.fail())throw std::runtime_error("Could not close file: " + filepath);
	}
	catch (const std::exception& e)
	{
		std::cerr << "exception in " << filepath << ": " << e.what() << "\n";
	}
	return true;
}

void TriviaQuestion::SetValues(const std::string& q, const std::string& correct,
	const std::string& w1, const std::string& w2, const std::string& w3)
{
	question = q;
	correctAnswer = correct;
	wrongAnswers[0] = w1;
	wrongAnswers[1] = w2;
	wrongAnswers[2] = w3;
}

std::string TriviaQuestion::GetQuestion() const { return question; }
std::string TriviaQuestion::GetCorrectAnswer() const { return correctAnswer; }
std::string TriviaQuestion::GetWrongAnswer(int index) const { return wrongAnswers[index]; }

bool TriviaQuestion::CreateQuestions()
{
	TriviaQuestion q;

	static std::string themeName;
	static int num = 0;
	
	auto quickSave = [&q]()
		{
			std::string path = "questions/";
			path.append(themeName);
			path.append("/q_");
			path.append(std::to_string(num));
			path.append(".what");

			q.SaveToBinary(path);

			num++;
		};

	auto changeTheme = [](Themes theme)
		{
			themeName = ThemeString(theme);
			num = 0;
		};

	changeTheme(Themes::SCIENCE);

	q.SetValues(
		"Question",
		"Correct",
		"Wrong 1",
		"Wrong 2",
		"Wrong 3"
	);

	quickSave();

	q.SetValues(
		"Question_2",
		"Correct_2",
		"Wrong 1_2",
		"Wrong 2_2",
		"Wrong 3_2"
	);

	quickSave();


	changeTheme(Themes::HISTORY);

	q.SetValues(
		"Question",
		"Correct",
		"Wrong 1",
		"Wrong 2",
		"Wrong 3"
	);

	quickSave();

	return true;
}
