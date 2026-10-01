#include "PmergeMe.hpp"
#include <climits>
#include <cstdlib>
#include <cctype>
#include <ctime>
#include <cerrno>
#include <iostream>

bool input(const char *text, int &value)
{
	if (*text == '\0')
		return false;
	for (const char *current = text; *current; ++current)
		if (std::isdigit(static_cast<unsigned char>(*current)) == 0)
			return false;
	errno = 0;
	long parsed = std::strtol(text, 0, 10);
	if (errno != 0 || parsed <= 0 || parsed > INT_MAX)
		return false;
	value = static_cast<int>(parsed);
	return true;
}

int main(int ac, char **av) 
{
	std::vector<int> v;
	std::deque<int> d;
	if (ac < 2)
	{
		std::cerr << "Error" << std::endl;
		return 1;
	}
	for (int i = 1; i < ac; i++)
    {
		int j;
		if (!input(av[i], j))
		{
			std::cerr << "Error" << std::endl;
			return 1;
		}
		v.push_back(j);
		d.push_back(j);
	}
	std::cout << "Before: ";
	for (std::vector<int>::iterator it = v.begin(); it != v.end(); it++)
		std::cout << *it << " ";
	std::cout << std::endl;
	struct timespec start, end = {};
	clock_gettime(CLOCK_REALTIME, &start);
	fordJohnsonSort(v);
	clock_gettime(CLOCK_REALTIME, &end);
	std::cout << "After: ";

	for (std::vector<int>::iterator it = v.begin(); it != v.end(); it++)
		std::cout << *it << " ";

	std::cout << std::endl;
	double time = (end.tv_sec - start.tv_sec) * 1000000. + (end.tv_nsec - start.tv_nsec) / 1000.;
	std::cout << "Time to process a range of " << v.size() <<  " elements with std::vector : " << time << " us" << std::endl;
	clock_gettime(CLOCK_REALTIME, &start);
	fordJohnsonSort(d);
	clock_gettime(CLOCK_REALTIME, &end);
	time = (end.tv_sec - start.tv_sec) * 1000000. + (end.tv_nsec - start.tv_nsec) / 1000.;
	std::cout << "Time to process a range of " << d.size() <<  " elements with std::deque : " << time << " us" << std::endl;

	return 0;
}