#ifndef PMERGEME_HPP
# define PMERGEME_HPP

# include <deque>
# include <vector>

class PMergeMe
{
	public:
		static std::deque<int> sortDeque(char **argv);
		static std::vector<int> sortVector(char **argv);
		static void print(const std::deque<int> &arr);
		static void print(const std::vector<int> &arr);
};

#endif
