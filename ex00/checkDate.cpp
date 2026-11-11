#include "btc.hpp"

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

bool checkDate(const std::string &date)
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