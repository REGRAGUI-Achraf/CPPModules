#include <iostream>
#include <string>
#include "array.hpp"

int main(void)
{
	// tableau vide
	Array<int> empty;
	std::cout << "taille: " << empty.size() << std::endl;
	// tab 5 int
	std::cout << "--tab with 5 int-- " << std::endl;

	Array<int> tab(5);
	std::cout << "taille: " << tab.size() << std::endl;
	for (unsigned int i = 0; i < tab.size(); ++i)
		std::cout << "tab[" << i << "] = " << tab[i] << std::endl; // doit afficher 0

	std::cout << "-- remplissage --" << std::endl;
	for (unsigned int i = 0; i < tab.size(); ++i)
		tab[i] = (i + 1) * 10;
	for (unsigned int i = 0; i < tab.size(); ++i)
		std::cout << "tab[" << i << "] = " << tab[i] << std::endl;

	// copy Constructeur : deep copy
	std::cout << "-- constructeur par copie --" << std::endl;
	Array<int> copyTab(tab);
	copyTab[0] = 999;
	std::cout << "tab[0] = " << tab[0] << std::endl;
	std::cout << "copyTab[0] = " << copyTab[0] << std::endl;

	// exception
	try
	{
		std::cout << tab[100] << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << "Exception: " << e.what() << std::endl;
	}

	const Array<int> constTab(tab);
	try
	{
		std::cout << constTab[50] << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << "Exception (const): " << e.what() << std::endl;
	}

	// std::string
	Array<std::string> strArr(3);
	strArr[0] = "Hello";
	strArr[1] = "42";
	strArr[2] = "Array";
	for (unsigned int i = 0; i < strArr.size(); ++i)
		std::cout << strArr[i] << std::endl;

	return 0;
}