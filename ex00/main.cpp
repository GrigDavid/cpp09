#include "btc.hpp"

int main(int argc, char **argv)
{
	if (argc != 2)
	{
		std::cerr << "Error: could not open file.\n";
		return (1);
	}

	std::map<std::string, double> rates;
	try
	{
		rates = readDB("./cpp_09/data.csv");
		readInput(argv[1], rates);

		//for (std::map<std::string, double>::iterator it = rates.begin(); it != rates.end(); ++it)
		//{
		//	std::cout << std::fixed << std::setprecision(3) << it->first << " => " << it->second << std::endl;
		//	//std::cout << it->first << " => " << getRate(rates, it->first) << std::endl;
		//}
	}
	catch(const std::exception& e)
	{
		std::cerr << e.what() << '\n';
		return (1);
	}


	return (0);
}