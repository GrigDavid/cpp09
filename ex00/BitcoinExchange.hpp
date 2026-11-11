#ifndef BITCOINEXCHANGE_HPP
# define BITCOINEXCHANGE_HPP

# include <iostream>
# include <string>
# include <map>
# include <fstream>
# include <stdexcept>
# include <cstdlib>
# include <cerrno>

std::map<std::string, double> readDB(const std::string &name);
void readInput(const std::string &name, const std::map<std::string, double> &db);

#endif