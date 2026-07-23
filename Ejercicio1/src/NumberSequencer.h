#pragma once

#include <concepts>
#include <vector>

class INumberSequencer
{
public:
	virtual ~INumberSequencer() = default;
};

template <typename T>
concept Num = std::integral<T> || std::floating_point<T>;

template <Num T>
class NumberSequencer : public INumberSequencer
{
public:
	NumberSequencer() = default;
	~NumberSequencer() override = default;

	int GetMaxLength() { return maxLength; }
	void SetMaxLength(int newLength) { maxLength = newLength; }

	T GetMinRandom() { return minRandom; }
	void SetMinRandom(T newMin) { minRandom = newMin; }

	T GetMaxRandom() { return maxRandom; }
	void SetMaxRandom(T newMax) { maxRandom = newMax; }

	T NextNumber();

private:

	T RandomInRange(T min, T max);

	int maxLength = 5;

	std::vector<T> numbers;

	T minRandom;
	T maxRandom;

	T result = 0;
};