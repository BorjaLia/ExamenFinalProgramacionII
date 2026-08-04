#pragma once

class DevMode
{
public:
	DevMode();
	~DevMode();

	static void SetMode(bool value);

	static bool IsDevMode() { return devMode; };
	
	static void SetBorder();

private:

	static bool devMode;
};