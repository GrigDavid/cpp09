#include <iostream>
#include <deque>
#include <cstdlib>

void thatFuckingOrder(int last)
{
	int power = 2;
	int prev = 1;
	int cur = 1;

	while (cur < last)
	{
		power *= 2;
		cur = power - prev;
		if (cur > last)
			cur = last;
		for (int i = cur; i > prev; --i)
		{

			//insertInPos(res, losers[i - 1], i);
		}
		prev = cur;
	}
}






void insertI(std::deque<int>& order,
			const std::deque<int>& arr,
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


int indexArrToJac(int n)
{
	return ((n + 1) / 2);
}

int indexJacToArr(int n)
{
	return (n * 2 - 1);
}

void swapRange(std::deque<int> &arr, size_t a, size_t b, size_t step)
{
	for(size_t i = 0; i < step; ++i)
		std::swap(arr[i + a], arr[i + b]);
}

void sort(std::deque<int> &arr, size_t step = 1)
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
	std::deque<int> order;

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
	std::deque<int> sorted;
	for (size_t i = 0; i < order.size(); i++)
	{
		sorted.insert(sorted.end(), arr.begin() + order[i] * step, arr.begin() + (order[i] + 1) * step);
	}
	sorted.insert(sorted.end(), arr.begin() + order.size() * step, arr.end());
	arr.swap(sorted);
}

void printArr(const std::deque<int> &arr)
{
	for (size_t i = 0; i < arr.size(); i++)
	{
		std::cout << arr[i] << std::endl;
	}
}


int main(int argc, char **argv)
{
	std::deque<int> arr;

	for (int i = 1; i < argc; ++i)
	{
		arr.push_back(std::atoi(argv[i]));
	}
	sort(arr);
	printArr(arr);
	return (0);
}
