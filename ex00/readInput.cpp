#include "btc.hpp"

static double getRate(std::map<std::string, double> rates, const std::string &date)
{
	std::map<std::string, double>::iterator it = rates.upper_bound(date);

	if (it == rates.begin())
	{
		return (-1);
	}
	return ((--it)->second);
}

static bool checkValue(const std::string &val)
{
	for (size_t i = 0; i < val.length(); i++)
	{
		if (val.at(i) < '0' || val.at(i) > '9')
			return (false);
	}
	return (true);
}

static double getRes(double rate, const std::string &valueStr)
{
	double value  = readDouble(valueStr);
	if (errno == ERANGE)
	if (rate < 0)
		return (-1);
	if (value < 0)
		return (value);
	if (value > 1000)
		return (-1);
	return (rate * value);
}

void readInput(const std::string &name, const std::map<std::string, double> &db)
{
	std::ifstream	inputFile(name.c_str());
	std::size_t		sepPos;
	double			res;
	double			rate;

	if (!inputFile)
	{
		throw std::runtime_error("Error: could not open file " + name + ".");
	}

	std::string buf;
	if (!std::getline(inputFile, buf))
		throw std::runtime_error("Error: Empty file " + name + ".");
	if (buf != "date | value")
		throw std::runtime_error("Error: Wrong header in file " + name + ": " + buf + ".");
	while (std::getline(inputFile, buf))
	{
		//IMPORTANT: replace all throws, this part should print error and move to the next input
		sepPos = buf.find(" | ");
		if (sepPos == std::string::npos)
		{
			std::cout << "Error: bad input => " << buf << std::endl;
			continue;
		}
		std::string date = buf.substr(0, sepPos);
		std::string value = buf.substr(sepPos + 3, buf.length() - sepPos - 3);
		if (!checkDate(date))
		{
			std::cout << "Error: bad input => " << buf << std::endl;
			continue;
		}
		if (!checkValue(value))
		{
			continue;
		}
		rate = getRate(db, date);
		if (rate < 0)
		{
			std::cout << "Couldn't find date: " << buf << std::endl;
			continue;
		}
		res = getRes(rate, value);
		if (res == -1)
			std::cout << "Error: too large a number." << std::endl;
		else if (res == -2)
			std::cout << "Error: bad input => " << buf << std::endl;
		else if (res == -3)
			std::cout << "Error: not a positive number." << std::endl;
		if (res < 0)
			continue;
		std::cout << date << " => " << value << " = " << res << std::endl;
	}
}