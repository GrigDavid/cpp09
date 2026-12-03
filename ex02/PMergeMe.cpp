#include "PMergeMe.hpp"
#include <cstdlib>
#include <iostream>

template <typename T>
static void insertI(T& order,
			const T& arr,
			int loserChunk,
			size_t step,
			int start,
			int end)
{
    if (start == end)
    {
        order.insert(order.begin() + start, loserChunk);
        return;
    }

    int middle = start + (end - start) / 2;

    int middleValue = arr[(order[middle] + 1) * step - 1];
    int loserValue = arr[(loserChunk + 1) * step - 1];

    if (middleValue < loserValue)
        insertI(order, arr, loserChunk, step, middle + 1, end);
    else
        insertI(order, arr, loserChunk, step, start, middle);
}


static int indexArrToJac(int n)
{
	return ((n + 1) / 2);
}

template <typename T>
static void swapRange(T &arr, size_t a, size_t b, size_t step)
{
	for(size_t i = 0; i < step; ++i)
		std::swap(arr[i + a], arr[i + b]);
}
template <typename T>
static void sort(T &arr, size_t step = 1)
{
	//recursion end
	if (step * 2 > arr.size())
		return ;
	//sorting winners
	for (size_t i = 0; i + step + step - 1 < arr.size(); i += 2 * step)
	{
		if (arr[i + step - 1] > arr[i + step + step - 1])
		{
			swapRange(arr, i, i + step, step);
		}
	}
	//recursion
	sort(arr, step * 2);

	//inserting losers
	T order;

	order.push_back(0);
	for (size_t i = 1; i < arr.size() / step; i += 2)
	{
		order.push_back(i);
	}

	//WARNING: this is 1 based indexing, not 0
	int power = 2;
	int prev = 1;
	int cur = 1;
	int last = indexArrToJac(static_cast<int>(arr.size() / step));

	while (cur < last)
	{
		power *= 2;
		cur = power - prev;
		if (cur > last)
			cur = last;
		for (int i = cur; i > prev; --i)
		{
			int loserChunk = 2 * i - 2;
			int partnerChunk = 2 * i - 1;

			int limit = 0;
			while (limit < static_cast<int>(order.size())
				&& order[limit] != partnerChunk)
			{
				++limit;
			}

			insertI(order, arr, loserChunk, step, 0, limit);
		}
		prev = cur;
	}

	//rebuilding arr by order
	T sorted;
	for (size_t i = 0; i < order.size(); i++)
	{
		sorted.insert(sorted.end(), arr.begin() + order[i] * step, arr.begin() + (order[i] + 1) * step);
	}
	sorted.insert(sorted.end(), arr.begin() + order.size() * step, arr.end());
	arr.swap(sorted);
}

std::deque<int> PMergeMe::sortDeque(char **argv)
{
	std::deque<int> arr;

	for (int i = 1; argv[i]; ++i)
	{
		arr.push_back(std::atoi(argv[i]));
	}
	sort<std::deque<int> >(arr);
	return (arr);
}

std::vector<int> PMergeMe::sortVector(char **argv)
{
	std::vector<int> arr;

	for (int i = 1; argv[i]; ++i)
	{
		arr.push_back(std::atoi(argv[i]));
	}
	sort<std::vector<int> >(arr);
	return (arr);
}

void PMergeMe::print(const std::deque<int> &arr)
{
	for (size_t i = 0; i < arr.size(); i++)
	{
		std::cout << arr[i] << std::endl;
	}
}

void PMergeMe::print(const std::vector<int> &arr)
{
	for (size_t i = 0; i < arr.size(); i++)
	{
		std::cout << arr[i] << std::endl;
	}
}
