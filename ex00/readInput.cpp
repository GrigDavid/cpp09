#include "btc.hpp"

double getRes(double rate, const std::string &valueStr)
{
	double value  = readDouble(valueStr);
	if (value < 0 || value > 1000)
		return (-1);
	return (rate * value);
}

void readInput(const std::string &name, const std::map<std::string, double> &db)
{
	std::ifstream inputFile(name.c_str());

	if (!inputFile)
	{
		throw std::runtime_error("Error: could not open file " + name + ".");
	}

	std::string buf;
	if (!std::getline(inputFile, buf))
		throw std::runtime_error("Error: Empty file " + name + ".");
	if (buf != "date,value")
		throw std::runtime_error("Error: Wrong header in file " + name + ": " + buf + ".");
	std::size_t sepPos;
	double res;
	while (std::getline(inputFile, buf))
	{
		//IMPORTANT: replace all throws, this part should print error and move to the next input


		sepPos = buf.find(",");
		if (sepPos == std::string::npos)
		{
			std::cout << "Error: bad input => " << buf << std::endl;
			continue;
		}
		std::string date = buf.substr(0, sepPos);
		std::string value = buf.substr(sepPos + 1, buf.length() - sepPos - 1);
		if (!checkDate(date))
		{
			std::cout << "Error: Invalid date => " << buf << std::endl;
			continue;
		}
		res = getRes(getRate(db, date), value);
		if (res < 0)
		{
			std::cout << "Error: Invalid value => " << buf << std::endl;//overflow, number too big and negative number should print different messages
			continue;
		}
		std::cout << date << " => " << value << " = " << res << std::endl;
		//output rate or error
	}
}