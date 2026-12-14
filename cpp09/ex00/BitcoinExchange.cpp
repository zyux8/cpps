#include "BitcoinExchange.hpp"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstdlib>
#include <stdexcept>

BitcoinExchange::BitcoinExchange() {
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other) {
	_database = other._database;
}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other) {
	if (this != &other)
		_database = other._database;
	return *this;
}

BitcoinExchange::~BitcoinExchange() {
}

// ------------------------------------------------------------------
// Helpers
// ------------------------------------------------------------------

// removes a '\r' at the end of a line (files saved on Windows have it)
static void removeCarriageReturn(std::string &line) {
	if (!line.empty() && line[line.length() - 1] == '\r')
		line.erase(line.length() - 1);
}

bool BitcoinExchange::isLeapYear(int year) const {
	if (year % 400 == 0)
		return true;
	if (year % 100 == 0)
		return false;
	return (year % 4 == 0);
}

// a valid date looks like "2011-01-03" (Year-Month-Day)
bool BitcoinExchange::isValidDate(const std::string &date) const {
	if (date.length() != 10 || date[4] != '-' || date[7] != '-')
		return false;

	for (size_t i = 0; i < date.length(); i++) {
		if (i == 4 || i == 7)
			continue;
		if (date[i] < '0' || date[i] > '9')
			return false;
	}

	int year = std::atoi(date.substr(0, 4).c_str());
	int month = std::atoi(date.substr(5, 2).c_str());
	int day = std::atoi(date.substr(8, 2).c_str());

	if (month < 1 || month > 12 || day < 1)
		return false;

	int daysInMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	if (isLeapYear(year))
		daysInMonth[1] = 29;

	if (day > daysInMonth[month - 1])
		return false;
	return true;
}

// accepts integers and floats like "3", "-1", "1.2", "0.5"
bool BitcoinExchange::isValidNumber(const std::string &str) const {
	size_t i = 0;
	bool hasDigit = false;
	bool hasDot = false;

	if (str.empty())
		return false;
	if (str[0] == '-' || str[0] == '+')
		i++;

	while (i < str.length()) {
		if (str[i] >= '0' && str[i] <= '9')
			hasDigit = true;
		else if (str[i] == '.' && hasDot == false)
			hasDot = true;
		else
			return false;
		i++;
	}
	return hasDigit;
}

// returns the price for this date, or for the closest LOWER date
// (the date must not be earlier than the first date of the database)
double BitcoinExchange::getRate(const std::string &date) const {
	// lower_bound returns the first date that is >= our date
	std::map<std::string, double>::const_iterator it = _database.lower_bound(date);

	// the exact date is in the database
	if (it != _database.end() && it->first == date)
		return it->second;

	// otherwise take the date just before it
	--it;
	return it->second;
}

// ------------------------------------------------------------------
// Database (data.csv)
// ------------------------------------------------------------------

void BitcoinExchange::loadDatabase(const std::string &filename) {
	std::ifstream file(filename.c_str());
	if (!file.is_open())
		throw std::runtime_error("Error: could not open database.");

	std::string line;
	bool firstLine = true;

	while (std::getline(file, line)) {
		removeCarriageReturn(line);

		// skip the header line
		if (firstLine) {
			firstLine = false;
			if (line == "date,exchange_rate")
				continue;
		}
		if (line.empty())
			continue;

		// a line looks like "2009-01-02,0"
		size_t comma = line.find(',');
		if (comma == std::string::npos)
			throw std::runtime_error("Error: bad line in database => " + line);

		std::string date = line.substr(0, comma);
		std::string rate = line.substr(comma + 1);

		if (!isValidDate(date) || !isValidNumber(rate) || std::atof(rate.c_str()) < 0)
			throw std::runtime_error("Error: bad line in database => " + line);

		_database[date] = std::atof(rate.c_str());
	}

	if (_database.empty())
		throw std::runtime_error("Error: database is empty.");
}

// ------------------------------------------------------------------
// Input file
// ------------------------------------------------------------------

void BitcoinExchange::processLine(const std::string &line) const {
	// a line looks like "2011-01-03 | 3"
	size_t separator = line.find(" | ");
	if (separator == std::string::npos) {
		std::cout << "Error: bad input => " << line << std::endl;
		return;
	}

	std::string date = line.substr(0, separator);
	std::string valueStr = line.substr(separator + 3);

	if (!isValidDate(date) || !isValidNumber(valueStr)) {
		std::cout << "Error: bad input => " << line << std::endl;
		return;
	}

	double value = std::atof(valueStr.c_str());
	if (value < 0) {
		std::cout << "Error: not a positive number." << std::endl;
		return;
	}
	if (value > 1000) {
		std::cout << "Error: too large a number." << std::endl;
		return;
	}

	// there is no lower date in the database for this one
	if (date < _database.begin()->first) {
		std::cout << "Error: no data for this date => " << date << std::endl;
		return;
	}

	double rate = getRate(date);
	std::cout << date << " => " << value << " = " << value * rate << std::endl;
}

void BitcoinExchange::processInput(const std::string &filename) const {
	std::ifstream file(filename.c_str());
	if (!file.is_open())
		throw std::runtime_error("Error: could not open file.");

	// without this, big results would be printed like 4.71159e+07
	std::cout << std::setprecision(10);

	std::string line;
	bool firstLine = true;

	while (std::getline(file, line)) {
		removeCarriageReturn(line);

		// skip the header line
		if (firstLine) {
			firstLine = false;
			if (line == "date | value")
				continue;
		}
		if (line.empty())
			continue;

		processLine(line);
	}
}
