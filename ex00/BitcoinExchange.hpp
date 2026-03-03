#pragma once

#include <string>
#include <map>

class BitcoinExchange
{
    private:
        std::map<std::string, double> _data;

    public:
        BitcoinExchange();
        ~BitcoinExchange();
        BitcoinExchange(const BitcoinExchange &copy);
        BitcoinExchange &operator=(const BitcoinExchange &copy);

        void readData(const std::string &filename);
        void processInput(const std::string &filename);

        std::map<std::string, double> getData() const;
};

std::ostream &operator<<(std::ostream &os, const BitcoinExchange &bt);