#pragma once

#include<vector>
#include<string>

enum class Themes
{
	SCIENCE = 0,
	HISTORY,
	CULTURE,
	GEOGRAPHY,
	GAMING,
	AMOUNT
};
namespace theme
{
	static std::vector<std::string> themeNames = {
	"Science",
	"History",
	"Culture",
	"Geography",
	"Gaming"
	};
}

std::string ThemeString(Themes theme);
