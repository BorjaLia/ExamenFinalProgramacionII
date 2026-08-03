#pragma once

#include<vector>
#include<string>

enum class Themes
{
	SCIENCE = 0,
	HISTORY,
	CULTURE,
	AMOUNT
};
namespace theme
{
	static std::vector<std::string> themeNames = {
	"Science",
	"History",
	"Culture"
	};
}

std::string ThemeString(Themes theme);
