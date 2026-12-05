#include "PmergeMe.hpp"

PmergeMe::PmergeMe()
{}

PmergeMe::PmergeMe(const PmergeMe &)
{}

PmergeMe &PmergeMe::operator=(const PmergeMe &)
{
	return *this;
}

PmergeMe::~PmergeMe()
{}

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
static void mergeInsertion(T &arr, size_t step = 1)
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
	mergeInsertion(arr, step * 2);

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

			int limit = cur + prev - 1;
			if (limit > static_cast<int>(order.size()))
				limit = static_cast<int>(order.size());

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

std::deque<int> PmergeMe::sort(std::deque<int> arr)
{
	mergeInsertion<std::deque<int> >(arr);
	return (arr);
}

std::vector<int> PmergeMe::sort(std::vector<int> arr)
{
	mergeInsertion<std::vector<int> >(arr);
	return (arr);
}

void PmergeMe::print(const std::deque<int> &arr)
{
	for (size_t i = 0; i < arr.size(); i++)
	{
		std::cout << arr[i] << " ";
	}
	std::cout << std::endl;
}

void PmergeMe::print(const std::vector<int> &arr)
{
	for (size_t i = 0; i < arr.size(); i++)
	{
		std::cout << arr[i] << " ";
	}
	std::cout << std::endl;
}


int parseNumber(const char *str)
{
    if (!str || !*str)
        throw std::invalid_argument("Error");

    int number = 0;

    for (int i = 0; str[i]; ++i)
    {
        if (str[i] < '0' || str[i] > '9')
            throw std::invalid_argument("Error");

        int digit = str[i] - '0';

        // Check before multiplication and addition to avoid overflow.
        if (number > (INT_MAX - digit) / 10)
            throw std::out_of_range("Error");

        number = number * 10 + digit;
    }

    if (number == 0)
        throw std::invalid_argument("Error");

    return number;
}




template <typename T>
T	parseInput(int argc, char ** argv)
{
	T arr;
	int num;

	if (argc < 2)
		throw std::invalid_argument("Error");
	for (int i = 1; argv[i]; ++i)
	{
		num = parseNumber(argv[i]);
		arr.push_back(num);
	}
	return arr;
}

void PmergeMe::compare(int argc, char **argv)
{


	std::deque<int> before = parseInput<std::deque<int> >(argc, argv);
	std::cout << "Before: ";
	print (before);
	std::cout << "After: ";
	struct timeval	start, end;
	gettimeofday(&start, NULL);
	std::deque<int> deq = parseInput<std::deque<int> >(argc, argv);
	deq = sort(deq);
	gettimeofday(&end, NULL);
	double	timeDeq = static_cast<double>(end.tv_sec - start.tv_sec) * 1e6 + static_cast<double>(end.tv_usec - start.tv_usec);
	print (deq);
	gettimeofday(&start, NULL);
	std::vector<int> vec = parseInput<std::vector<int> >(argc, argv);
	vec = sort(vec);
	gettimeofday(&end, NULL);
	double timeVec = static_cast<double>(end.tv_sec - start.tv_sec) * 1e6 + static_cast<double>(end.tv_usec - start.tv_usec);
	std::cout << "Time to process a range of "  << deq.size() << " elements with std::deque<int> : " << std::fixed << std::setprecision(5) << timeDeq << " us" <<std::endl;
	std::cout << "Time to process a range of "  << deq.size() << " elements with std::vector<int> : " << timeVec << " us" <<std::endl;
}
