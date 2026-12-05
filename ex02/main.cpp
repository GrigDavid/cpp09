#include "PmergeMe.hpp"


int main(int argc, char **argv)
{
	try{
		PmergeMe::compare(argc, argv);
	}
	catch(std::exception &e)
	{
		std::cerr << e.what() << "\n";
		return (1); 
	}
	return (0);

}