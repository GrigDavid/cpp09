#ifndef BTC_HPP
# define BTC_HPP

# include <iostream>
# include <string>
# include <map>
# include <fstream>
# include <stdexcept>
# include <cstdlib>
# include <cerrno>

bool checkDate(const std::string &date);
std::map<std::string, double> readDB(const std::string &name);
void readInput(const std::string &name, const std::map<std::string, double> &db);

#endif