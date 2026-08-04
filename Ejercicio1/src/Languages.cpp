#include "Languages.h"

std::string LanguageString(Languages language)
{
	return lang::languageNames[static_cast<int>(language)];
}

std::string LanguageCodeString(Languages language)
{
	return lang::languageCodes[static_cast<int>(language)];
}
