#include "BitcoinExchange.hpp"

//for checking date validity
static int	readDateSeg(const std::string& num, size_t len)
{
	int res;

	if (num.length() != len)
		return (-1);
	for (size_t i = 0; i < len; i++)
	{
		if (num.at(i) < '0' || num.at(i) > '9')
			return (-1);
	}
	res = static_cast<int>(std::strtol(num.c_str(), NULL, 10));
	return (res);
}

static bool isLeapYear(int year)
{
	if (year % 400 == 0)
		return ((true));
	else if (year % 100 == 0)
		return (false);
	else if (year % 4 == 0)
		return (true);
	return (false);
}

static bool checkDate(const std::string &date)
{
	int year;
	int month;
	int day;

	if (date.length() != 10)
		return (false);
	if (date.at(4) != '-' || date.at(7) != '-')
		return (false);
	year = readDateSeg(date.substr(0, 4), 4);
	month = readDateSeg(date.substr(5, 2), 2);
	day = readDateSeg(date.substr(8, 2), 2);
	if (year <= 0 || month <= 0 || month > 12 || day <= 0)
		return (false);
	int monthDays[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	if (isLeapYear(year))
		monthDays[1]++;
	if (day > monthDays[month - 1])
		return (false);
	return (true);
}

//for reading csv database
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


//for reading input file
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