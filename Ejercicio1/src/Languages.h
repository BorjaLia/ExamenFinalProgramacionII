#pragma once

#include<vector>
#include<string>

enum class Languages
{
	ENGLISH = 0,
	SPANISH,
	AMOUNT
};

namespace lang
{
	static std::vector<std::string> languageNames = {
	"English",
	"Spanish"
	};

	static std::vector<std::string> languageCodes = {
	"en",
	"es"
	};
}

std::string LanguageString(Languages language);

std::string LanguageCodeString(Languages language);