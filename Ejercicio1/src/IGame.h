#pragma once

class IGame
{
public:
	IGame() = default;
	~IGame() = default;

	virtual void Initialize() = 0;
	virtual void Run() = 0;
	virtual void Shutdown() = 0;

private:

	virtual void DrawGameBorder() = 0;
};