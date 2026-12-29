#include "PhoneBook.hpp"
#include <iostream>
#include <string>

std::string trim(const std::string &str)
{
	std::string result = "";
	int start = 0;
	int end = str.length() - 1;

	while (start <= end)
	{
		if (str[start] == ' ')
			start++;
		else
			break;
	}

	while (end >= start)
	{
		if (str[end] == ' ')
			end--;
		else
			break;
	}

	int i = start;
	while (i <= end)
	{
		result = result + str[i];
		i++;
	}

	return result;
}

int main() 
{
    PhoneBook phoneBook;
    std::string command;

    while (true) 
    {
        std::cout << "Enter command: ";
        if (!std::getline(std::cin, command)) 
        {
            std::cout << std::endl;
            break;
        }

        command = trim(command);

        if (command == "ADD")
            phoneBook.addContact();
        else if (command == "SEARCH")
            phoneBook.searchContacts();
        else if (command == "EXIT")
            break;
    }

    return 0;
}
