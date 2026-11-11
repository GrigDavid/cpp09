#include "btc.hpp"

static double getRate(const std::map<std::string, double> &rates, const std::string &date)
{
	std::map<std::string, double>::const_iterator it = rates.upper_bound(date);

	if (it == rates.begin())
	{
		return (-1);
	}
	return ((--it)->second);
}


static double getRes(double rate, const std::string &valueStr, const std::string &buf)
{
	double val;
	char *endptr;

	val = std::strtod(valueStr.c_str(), &endptr);
	if (*endptr || valueStr == "" || val != val)
	{
		std::cout << "Error: bad input => " << buf << std::endl;
		return (-1);
	}
	else if (val < 0)
	{
		std::cout << "Error: not a positive number." << std::endl;
		return (-1);
	}
	else if (val > 1000)
	{
		std::cout << "Error: too large a number." << std::endl;
		return (-1);
	}
	return (rate * val);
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
		rate = getRate(db, date);
		if (rate < 0)
		{
			std::cout << "Error: bad input => " << buf << std::endl;
			continue;
		}
		res = getRes(rate, value, buf);
		if (res < 0)
			continue;
		std::cout << date << " => " << value << " = " << res << std::endl;
	}
}