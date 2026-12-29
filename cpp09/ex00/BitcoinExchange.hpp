#ifndef BITCOINEXCHANGE_HPP
# define BITCOINEXCHANGE_HPP

# include <string>
# include <map>

class BitcoinExchange
{
	public:
		BitcoinExchange();
		BitcoinExchange(const BitcoinExchange &other);
		BitcoinExchange &operator=(const BitcoinExchange &other);
		~BitcoinExchange();

		void	loadDatabase(const std::string &filename);
		void	processInputFile(const std::string &filename);

	private:
		std::map<std::string, double>	_database;

		double	getRate(const std::string &date) const;

		static bool			isLeapYear(int year);
		static bool			isValidDate(const std::string &date);
		static bool			parseValue(const std::string &str, double &value);
		static std::string	trim(const std::string &str);
};

#endif
