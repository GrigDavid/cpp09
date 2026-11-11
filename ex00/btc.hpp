#ifndef BTC_HPP
# define BTC_HPP

# include <iostream>
# include <string>
# include <bits/stdc++.h>//getline
# include <map>
# include <fstream>
# include <exception>
# include <iomanip>
# include <cstdlib>

bool checkDate(const std::string &date);
std::map<std::string, double> readDB(const std::string &name);
double getRate(std::map<std::string, double> rates, const std::string &date);
double readDouble(const std::string& rate);
void readInput(const std::string &name, const std::map<std::string, double> &db);

#endif