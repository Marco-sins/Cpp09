#include "BitcoinExchange.hpp"
#include <iostream>
#include <fstream>
#include <stdlib.h>

BitcoinExchange::BitcoinExchange() {}

BitcoinExchange::~BitcoinExchange() {}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &copy) : _data(copy._data) {}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &copy)
{
    if (this != &copy)
        _data = copy._data;
    return *this;
}

void BitcoinExchange::readData(const std::string &filename)
{
    std::ifstream file(filename.c_str());
    if (!file.is_open())
        throw std::runtime_error("Error: Could not open file");
    std::string line;
    std::getline(file, line);
    while (std::getline(file, line))
    {
        if (line != "date,exchange_rate")
        {
            std::string date = line.substr(0, line.find(','));
            std::string exchange = line.substr(line.find(',') + 1);
            _data[date] = std::atof(exchange.c_str());
        } 
    }
}

void BitcoinExchange::processInput(const std::string &filename)
{
    std::ifstream file(filename.c_str());
    if (!file.is_open())
        throw std::runtime_error("Error: Could not open file");
    std::string line;
    std::getline(file, line);
    while (std::getline(file, line))
    {
        if (line == "date | value ")
            continue;
        
        size_t delimiterPosition = line.find('|');
        if (delimiterPosition == std::string::npos)
        {
            std::cout << "Error: bad input" << std::endl;
            continue;
        }
    }
}

std::map<std::string, double> BitcoinExchange::getData() const
{
    return _data;   
}

std::ostream &operator<<(std::ostream &os, const BitcoinExchange &bt)
{
    std::map<std::string, double> data = bt.getData();
    std::map<std::string, double>::iterator it;
    for (it = data.begin(); it != data.end(); it++)
    {
        os << it->first << "," << it->second << std::endl;
    }
    return os;
}