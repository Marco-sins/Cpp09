#include "BitcoinExchange.hpp"
#include <iostream>

int main(int ac, char **av)
{
    if (ac != 2)
    {
        std::cout << "Error: Invalid arguments" << std::endl;
        return 1;
    }
    try
    {
        BitcoinExchange btc;
        btc.readData("data.csv");
        std::cout << btc << std::endl;
        btc.processInput(av[1]);
    }
    catch (std::exception &e)
    {
        std::cout << e.what() << std::endl;
        return 1;
    }
    return 0;
}