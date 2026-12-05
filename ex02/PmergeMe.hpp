#ifndef PMERGEME_HPP
# define PMERGEME_HPP

# include <deque>
# include <vector>

# include <cstdlib>
# include <iostream>
# include <iomanip>
# include <sys/time.h>
# include <algorithm>

# include <climits>
# include <stdexcept>

class PmergeMe
{
	public:
		static std::deque<int> sort(std::deque<int> arr);
		static std::vector<int> sort(std::vector<int> arr);
		static void print(const std::deque<int> &arr);
		static void print(const std::vector<int> &arr);
		static void compare(int argc, char **argv);
	private:
		PmergeMe();
		PmergeMe(const PmergeMe& other);
		PmergeMe &operator=(const PmergeMe &other);
		~PmergeMe();
};

#endif
