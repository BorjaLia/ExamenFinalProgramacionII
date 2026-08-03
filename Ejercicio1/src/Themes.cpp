#include "Themes.h"

std::string ThemeString(Themes theme)
{
	return theme::themeNames[static_cast<int>(theme)];
}
