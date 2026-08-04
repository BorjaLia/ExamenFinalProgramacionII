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
		"What is the study of fungi called?",
		"Mycology",
		"Fungology",
		"Mushromology",
		"Cuisine"
	);
	quickSave();

	q.SetValues(
		"What is the largest desert in the world?",
		"Antarctica",
		"Sahara",
		"Atacama",
		"Salinas Grandes"
	);
	quickSave();

	q.SetValues(
		"Roughly how long does it take for the sun’s light to reach Earth?",
		"8.5~ minutes",
		"2.2~ minutes",
		"30~ minutes",
		"1.5~ hours"
	);
	quickSave();

	q.SetValues(
		"What scale is used to measure the hardness of minerals?",
		"The Mohs’ scale",
		"The Euler's scale",
		"The diamond scale",
		"The Barometer"
	);
	quickSave();

	q.SetValues(
		"What is the hottest planet in our solar system?",
		"Venus",
		"Mercury",
		"Earth",
		"Saturn"
	);
	quickSave();

	changeTheme(Themes::HISTORY);

	q.SetValues(
		"What year did the French Revolution start?",
		"1789",
		"1815",
		"1763",
		"1799"
	);
	quickSave();

	q.SetValues(
		"Who was the first emperor of Rome?",
		"Augustus",
		"Cesar",
		"Romulus",
		"Spartano"
	);
	quickSave();

	q.SetValues(
		"How old was King Tutankhamun when he died?",
		"19",
		"24",
		"42",
		"50"
	);
	quickSave();

	q.SetValues(
		"What was the capital city of the Inca Empire?",
		"Cusco",
		"Yucatan",
		"Incaina",
		"Quetzalcoatl"
	);
	quickSave();

	q.SetValues(
		"Who was the first ruler of the Mongol Empire?",
		"Genghis Khan",
		"Yesün Temür",
		"Tolui Khan",
		"Ariq Böke"
	);
	quickSave();

	changeTheme(Themes::CULTURE);

	q.SetValues(
		"Who was Walt Disney’s favorite princess?",
		"Cinderella",
		"Sleeping Beauty",
		"Moana",
		"Snow white"
	);
	quickSave();

	q.SetValues(
		"What is the longest-running animated television show in the United States?",
		"The Simpsons",
		"Family guy",
		"Arthur",
		"Thomas and friends"
	);
	quickSave();

	q.SetValues(
		"What year did season one of RuPaul’s Drag Race premiere?",
		"2009",
		"2015",
		"2001",
		"2021"
	);
	quickSave();

	q.SetValues(
		"What city does Batman live in?",
		"Gotham",
		"New York",
		"Buenos aires",
		"Wakanda"
	);
	quickSave();

	q.SetValues(
		"What caused the original Joker to transform into the iconic villain?",
		"Vat of chemichals",
		"Acid",
		"Society",
		"Hit in the head"
	);
	quickSave();

	changeTheme(Themes::GEOGRAPHY);

	q.SetValues(
		"What is the largest ocean in the world?",
		"Pacific",
		"Atlantic",
		"Artic",
		"Indian"
	);
	quickSave();

	q.SetValues(
		"Where is the Nile river located?",
		"Egypt",
		"Chad",
		"Nigeria",
		"Bolivia"
	);
	quickSave();

	q.SetValues(
		"In which country is Machu Picchu located?",
		"Peru",
		"Chile",
		"Paraguay",
		"Korea"
	);
	quickSave();

	q.SetValues(
		"Gambia is surrounded by which country?",
		"Senegal",
		"Ivory coast",
		"Mozambique",
		"Vatican city"
	);
	quickSave();

	q.SetValues(
		"How many time zones does Australia have?",
		"3",
		"5",
		"2",
		"4"
	);
	quickSave();

	changeTheme(Themes::GAMING);

	q.SetValues(
		"What is the green crystal that hovers over heads in The Sims called?",
		"Plumbob",
		"SimStone",
		"Thingamajig",
		"Crystal"
	);
	quickSave();

	q.SetValues(
		"What was the first video game ever played in space?",
		"Tetris",
		"Minecraft",
		"Pong",
		"Space Invaders"
	);
	quickSave();

	q.SetValues(
		"What’s the agent number of Hitman’s main character?",
		"47",
		"22",
		"77",
		"42"
	);
	quickSave();

	q.SetValues(
		"What kind of animal is Animal Crossing’s Isabelle?",
		"Dog",
		"Cat",
		"Bunny",
		"Hamster"
	);
	quickSave();

	q.SetValues(
		"In Sonic the Hedgehog, which animal is Knuckles based on?",
		"Echidna",
		"Hedgehog",
		"Fox",
		"Elephant"
	);
	quickSave();
	return true;
}
