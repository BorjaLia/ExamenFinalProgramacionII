#pragma once

#include "NumberSequencer.h"

template<Num T>
T NumberSequencer<T>::NextNumber()
{
	T tempMin = ((-result) > minRandom) ? -result : minRandom;

	if (tempMin > maxRandom)
	{
		tempMin = maxRandom;
	}

	T num = RandomInRange(tempMin, maxRandom);

	numbers.push_back(num);

	result += num;

	return num;
}

template<Num T>
T NumberSequencer<T>::RandomInRange(T min,T max)
{
	if constexpr (std::floating_point<T>)
	{
		int scaledRange = static_cast<int>((max - min) * 100);
		double randomOffset = (std::rand() % (scaledRange + 1)) / 100.0;
		return min + static_cast<T>(randomOffset);
	}
	else
	{
		return (min + (std::rand() % static_cast<int>(max - min + 1)));
	}
}
