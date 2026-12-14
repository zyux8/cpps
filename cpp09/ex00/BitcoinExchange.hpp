#ifndef BITCOINEXCHANGE_HPP
# define BITCOINEXCHANGE_HPP

# include <string>
# include <map>

class BitcoinExchange {
	private:
		// date ("YYYY-MM-DD") -> bitcoin price on that date
		// a std::map keeps the dates sorted, which makes it easy to find
		// the closest lower date
		std::map<std::string, double>	_database;

		bool	isLeapYear(int year) const;
		bool	isValidDate(const std::string &date) const;
		bool	isValidNumber(const std::string &str) const;
		double	getRate(const std::string &date) const;
		void	processLine(const std::string &line) const;

	public:
		BitcoinExchange();
		BitcoinExchange(const BitcoinExchange &other);
		BitcoinExchange &operator=(const BitcoinExchange &other);
		~BitcoinExchange();

		void	loadDatabase(const std::string &filename);
		void	processInput(const std::string &filename) const;
};

#endif
