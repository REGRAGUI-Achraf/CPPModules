#include "BitcoinExchange.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <stdexcept>

BitcoinExchange::BitcoinExchange() {}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other)
	: _database(other._database)
{}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other)
{
	if (this != &other)
		_database = other._database;
	return (*this);
}

BitcoinExchange::~BitcoinExchange() {}

std::string	BitcoinExchange::trim(const std::string &str)
{
	size_t	start = str.find_first_not_of(" \t\r\n");
	if (start == std::string::npos)
		return ("");
	size_t	end = str.find_last_not_of(" \t\r\n");
	return (str.substr(start, end - start + 1));
}

bool	BitcoinExchange::isLeapYear(int year)
{
	return ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0);
}

bool	BitcoinExchange::isValidDate(const std::string &date)
{
	if (date.size() != 10)
		return (false);
	if (date[4] != '-' || date[7] != '-')
		return (false);
	for (size_t i = 0; i < date.size(); ++i)
	{
		if (i == 4 || i == 7)
			continue;
		if (!std::isdigit(static_cast<unsigned char>(date[i])))
			return (false);
	}

	int	year = std::atoi(date.substr(0, 4).c_str());
	int	month = std::atoi(date.substr(5, 2).c_str());
	int	day = std::atoi(date.substr(8, 2).c_str());

	if (month < 1 || month > 12)
		return (false);

	static const int	daysInMonth[12] =
		{31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	int	maxDay = daysInMonth[month - 1];
	if (month == 2 && isLeapYear(year))
		maxDay = 29;
	if (day < 1 || day > maxDay)
		return (false);
	return (true);
}

bool	BitcoinExchange::parseValue(const std::string &str, double &value)
{
	if (str.empty())
		return (false);
	std::istringstream	iss(str);
	iss >> value;
	if (iss.fail())
		return (false);
	std::string	extra;
	if (iss >> extra)
		return (false);
	return (true);
}

void	BitcoinExchange::loadDatabase(const std::string &filename)
{
	std::ifstream	file(filename.c_str());
	if (!file.is_open())
		throw (std::runtime_error("Error: could not open file."));

	std::string	line;
	std::getline(file, line);
	while (std::getline(file, line))
	{
		if (line.empty())
			continue;
		size_t	pos = line.find(',');
		if (pos == std::string::npos)
			continue;
		std::string	date = trim(line.substr(0, pos));
		std::string	valStr = trim(line.substr(pos + 1));
		double		value;
		if (!isValidDate(date) || !parseValue(valStr, value))
			continue;
		_database[date] = value;
	}
}

double	BitcoinExchange::getRate(const std::string &date) const
{
	std::map<std::string, double>::const_iterator	it = _database.lower_bound(date);

	if (it != _database.end() && it->first == date)
		return (it->second);
	if (it == _database.begin())
		throw (std::runtime_error("Error: no matching date in database."));
	--it;
	return (it->second);
}

void	BitcoinExchange::processInputFile(const std::string &filename)
{
	std::ifstream	file(filename.c_str());
	if (!file.is_open())
		throw (std::runtime_error("Error: could not open file."));

	std::string	line;
	std::getline(file, line);
	while (std::getline(file, line))
	{
		if (trim(line).empty())
			continue;

		size_t	pos = line.find('|');
		if (pos == std::string::npos)
		{
			std::cout << "Error: bad input => " << line << std::endl;
			continue;
		}

		std::string	date = trim(line.substr(0, pos));
		std::string	valStr = trim(line.substr(pos + 1));
		double		value;

		if (!isValidDate(date) || !parseValue(valStr, value))
		{
			std::cout << "Error: bad input => " << line << std::endl;
			continue;
		}
		if (value < 0)
		{
			std::cout << "Error: not a positive number." << std::endl;
			continue;
		}
		if (value > 1000)
		{
			std::cout << "Error: too large a number." << std::endl;
			continue;
		}

		try
		{
			double	rate = getRate(date);
			std::cout << date << " => " << valStr << " = "
				<< (value * rate) << std::endl;
		}
		catch (const std::exception &e)
		{
			std::cout << e.what() << std::endl;
		}
	}
}
