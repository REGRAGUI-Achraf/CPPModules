#include <iostream>
#include <vector>
#include <list>
#include <deque>
#include "easyfind.hpp"

int main()
{
	std::vector<int> vec;
	for (int i = 0; i < 5; i++)
		vec.push_back(i * 2);

	try
	{
		std::vector<int>::iterator it = easyfind(vec, 3);
		std::cout <<  *it << " found " << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "Exception: " << e.what() << std::endl;
	}
	 //const container test
	const std::vector<int> constvec(vec);
	try
	{
		std::vector<int>::const_iterator const_it = easyfind(constvec, 4);
		std::cout << *const_it << " found in const container" << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "Exception (const): " << e.what() << std::endl;
	}

	return (0);
}