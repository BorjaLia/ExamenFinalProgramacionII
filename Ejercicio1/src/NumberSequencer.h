#pragma once

#include <concepts>
#include <vector>

class INumberSequencer
{
public:
	virtual ~INumberSequencer() = default;

	virtual int GetMaxLength() = 0;
	virtual void SetMaxLength(int newLength) = 0;

	virtual int GetCurrentLength() = 0;

	virtual double GetNextNumberAsDouble() = 0;
	virtual double GetResultAsDouble() = 0;

	virtual void Reset() = 0;
};

template <typename T>
concept Num = std::integral<T> || std::floating_point<T>;

template <Num T>
class NumberSequencer : public INumberSequencer
{
public:
	NumberSequencer() {};
	~NumberSequencer() override = default;

	int GetMaxLength() override { return maxLength; }
	void SetMaxLength(int newLength) override { maxLength = newLength; }

	int GetCurrentLength() override { return numbers.size(); }

	T GetMinRandom() { return minRandom; }
	void SetMinRandom(T newMin) { minRandom = newMin; }

	T GetMaxRandom() { return maxRandom; }
	void SetMaxRandom(T newMax) { maxRandom = newMax; }

	T GetResult() { return result; }

	T NextNumber();

	double GetNextNumberAsDouble() override
	{
		return static_cast<double>(NextNumber());
	}

	double GetResultAsDouble() override
	{
		return static_cast<double>(GetResult());
	}

	void Reset() override
	{
		numbers.clear();
		result = 0;
	}

private:

	T RandomInRange(T min, T max);

	int maxLength = 5;

	std::vector<T> numbers;

	T minRandom = -10;
	T maxRandom = 10;

	T result = 0;
};

#include "NumberSequencer.tpp"