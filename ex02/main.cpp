#include <iostream>
#include "PMergeMe.hpp"


int main(int argc, char **argv)
{
	if (argc < 2)
	{
		std::cerr << "Error\n";
		return (1);
	}
	std::deque<int> arr = PMergeMe::sortDeque(argv);
	PMergeMe::print(arr);
}