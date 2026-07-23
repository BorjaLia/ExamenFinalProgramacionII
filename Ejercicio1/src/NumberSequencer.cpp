#include "NumberSequencer.h"

//template<Num T>
//NumberSequencer<T>::NumberSequencer()
//{
//}
//
//template<Num T>
//NumberSequencer<T>::~NumberSequencer()
//{
//}

template<Num T>
T NumberSequencer<T>::NextNumber()
{
	T tempMin = result + minRandom;


	T num = RandomInRange(tempMin,maxRandom);
	
	numbers.push_back(num);

	return T();
}

template<Num T>
T NumberSequencer<T>::RandomInRange(T min,T max)
{
	return (min + (std::rand() % (max - min + 1)));
}
