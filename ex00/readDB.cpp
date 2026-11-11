#include "btc.hpp"

static double	readDouble(const std::string& rate)
{
	double res;
	char *endptr;
	
	if (rate == "")
		return (-1);
	errno = 0;
	res = std::strtod(rate.c_str(), &endptr);
	if (errno == ERANGE || *endptr || res < 0 || res != res)
	{
		return (-1);
	}
	return (res);
}

static void	addToMap(std::map<std::string, double>& database, std::string& buf)
{
	std::size_t sepPos;

	sepPos = buf.find(",");
	if (sepPos == std::string::npos)
	{
		throw std::runtime_error("Error: Data format is wrong: " + buf + ".");
	}
	std::string date = buf.substr(0, sepPos);
	std::string rate = buf.substr(sepPos + 1, buf.length() - sepPos - 1);
	if (!checkDate(date))
	{
		throw std::runtime_error("Error: Date format is wrong: " + buf + ".");
	}
	double num = readDouble(rate);
	if (num < 0)
	{
		throw std::runtime_error("Error: Rate is wrong: " + buf + ".");
	}
	database[date] = num;
}

std::map<std::string, double> readDB(const std::string &name)
{
	std::ifstream inputFile(name.c_str());

	if (!inputFile)
	{
		throw std::runtime_error("Error: could not open file " + name + ".");
	}

	std::string buf;
	std::map<std::string, double> database;
	if (!std::getline(inputFile, buf))
		throw std::runtime_error("Error: Empty file " + name + ".");
	if (buf != "date,exchange_rate")
		throw std::runtime_error("Error: Wrong header in file " + name + ": " + buf + ".");
	while (std::getline(inputFile, buf))
	{
		addToMap(database, buf);
	}
	if (database.empty())
		throw std::runtime_error("Error: Empty file " + name + ".");
	return (database);
}
