#include "PhoneBook.hpp"
#include <iostream>

PhoneBook::PhoneBook() {
	currentIndex = 0;
	totalContacts = 0;
}

void PhoneBook::addContact() 
{
	Contact newContact;
	std::string input;

	// First Name
	input = "";
	while (input.empty())
	{
		std::cout << "Enter first name: ";
		if (!std::getline(std::cin, input))
			return;
		if (std::cin.eof())
			return;
		if (input.empty())
			std::cout << "First name cannot be empty!" << std::endl;
	}
	newContact.setFirstName(input);

	// Last Name
	input = "";
	while (input.empty())
	{
		std::cout << "Enter last name: ";
		if (!std::getline(std::cin, input))
			return;
		if (std::cin.eof())
			return;
		if (input.empty())
			std::cout << "Last name cannot be empty!" << std::endl;
	}
	newContact.setLastName(input);

	// Nickname
	input = "";
	while (input.empty())
	{
		std::cout << "Enter nickname: ";
		if (!std::getline(std::cin, input))
			return;
		if (std::cin.eof())
			return;
		if (input.empty())
			std::cout << "Nickname cannot be empty!" << std::endl;
	}
	newContact.setNickName(input);

	// Phone Number
	input = "";
	while (input.empty())
	{
		std::cout << "Enter phone number: ";
		if (!std::getline(std::cin, input))
			return;
		if (std::cin.eof())
			return;
		if (input.empty())
			std::cout << "Phone number cannot be empty!" << std::endl;
	}
	newContact.setPhoneNumber(input);

	// Darkest Secret
	input = "";
	while (input.empty())
	{
		std::cout << "Enter darkest secret: ";
		if (!std::getline(std::cin, input))
			return;
		if (std::cin.eof())
			return;
		if (input.empty())
			std::cout << "Darkest secret cannot be empty!" << std::endl;
	}
	newContact.setDarkestSecret(input);

	contacts[currentIndex] = newContact;
	currentIndex = (currentIndex + 1) % 8;
	if (totalContacts < 8)
		totalContacts++;
}

std::string PhoneBook::truncate(const std::string &str) const 
{
	if (str.length() > 10)
	{
		std::string result = "";
		int i = 0;
		while (i < 9)
		{
			result = result + str[i];
			i++;
		}
		result = result + ".";
		return result;
	}
	return str;
}

void PhoneBook::printColumn(const std::string &str) const
{
	int len = str.length();
	int spaces = 10 - len;
	int i = 0;
	
	if (spaces > 0)
	{
		while (i < spaces)
		{
			std::cout << " ";
			i++;
		}
	}
	std::cout << str;
}

void PhoneBook::displayAllContacts() const 
{
	printColumn("Index");
	std::cout << "|";
	printColumn("First Name");
	std::cout << "|";
	printColumn("Last Name");
	std::cout << "|";
	printColumn("Nickname");
	std::cout << std::endl;

	int i = 0;
	while (i < totalContacts)
	{
		if (i == 0)
			printColumn("0");
		else if (i == 1)
			printColumn("1");
		else if (i == 2)
			printColumn("2");
		else if (i == 3)
			printColumn("3");
		else if (i == 4)
			printColumn("4");
		else if (i == 5)
			printColumn("5");
		else if (i == 6)
			printColumn("6");
		else if (i == 7)
			printColumn("7");
		std::cout << "|";
		printColumn(truncate(contacts[i].getFirstName()));
		std::cout << "|";
		printColumn(truncate(contacts[i].getLastName()));
		std::cout << "|";
		printColumn(truncate(contacts[i].getNickName()));
		std::cout << std::endl;
		i++;
	}
}

void PhoneBook::searchContacts() const 
{
	if (totalContacts == 0)
	{
		std::cout << "No contacts available." << std::endl;
		return;
	}

	displayAllContacts();

	std::string input;
	std::cout << "Enter index to display: ";  
	if (!std::getline(std::cin, input))
		return;

	int index = -1;
	if (input.length() == 1)
	{
		if (input[0] == '0')
			index = 0;
		else if (input[0] == '1')
			index = 1;
		else if (input[0] == '2')
			index = 2;
		else if (input[0] == '3')
			index = 3;
		else if (input[0] == '4')
			index = 4;
		else if (input[0] == '5')
			index = 5;
		else if (input[0] == '6')
			index = 6;
		else if (input[0] == '7')
			index = 7;
	}

	if (index < 0)
	{
		std::cout << "Invalid index!" << std::endl;
		return;
	}
	if (index >= totalContacts)
	{
		std::cout << "Invalid index!" << std::endl;
		return;
	}

	std::cout << "First Name: " << contacts[index].getFirstName() << std::endl;
	std::cout << "Last Name: " << contacts[index].getLastName() << std::endl;
	std::cout << "Nickname: " << contacts[index].getNickName() << std::endl;
	std::cout << "Phone Number: " << contacts[index].getPhoneNumber() << std::endl;
	std::cout << "Darkest Secret: " << contacts[index].getDarkestSecret() << std::endl;
}
