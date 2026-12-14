#include "ScalarConverter.hpp"
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <cmath>
#include <climits>
#include <cctype>

ScalarConverter::ScalarConverter() {
}

ScalarConverter::ScalarConverter(const ScalarConverter &other) {
	(void)other;
}

ScalarConverter &ScalarConverter::operator=(const ScalarConverter &other) {
	(void)other;
	return *this;
}

ScalarConverter::~ScalarConverter() {
}

// ------------------------------------------------------------------
// 1. Find the type of the literal
// ------------------------------------------------------------------

// one character that is not a digit, like: a  *  ~
static bool isChar(const std::string &s) {
	return (s.length() == 1 && std::isprint(s[0]) && !std::isdigit(s[0]));
}

// optional sign, then only digits, like: 0  -42  +42
static bool isInt(const std::string &s) {
	size_t i = 0;

	if (s[i] == '+' || s[i] == '-')
		i++;
	if (i == s.length())
		return false;
	while (i < s.length()) {
		if (!std::isdigit(s[i]))
			return false;
		i++;
	}
	return true;
}

// optional sign, digits with exactly one dot, like: 0.0  -4.2  42.
static bool isDouble(const std::string &s) {
	size_t i = 0;
	int dots = 0;
	int digits = 0;

	if (s[i] == '+' || s[i] == '-')
		i++;
	while (i < s.length()) {
		if (s[i] == '.')
			dots++;
		else if (std::isdigit(s[i]))
			digits++;
		else
			return false;
		i++;
	}
	return (dots == 1 && digits > 0);
}

// a double with an 'f' at the end, like: 0.0f  -4.2f  42.0f
static bool isFloat(const std::string &s) {
	if (s.length() < 2 || s[s.length() - 1] != 'f')
		return false;
	return isDouble(s.substr(0, s.length() - 1));
}

static bool isPseudoFloat(const std::string &s) {
	return (s == "-inff" || s == "+inff" || s == "inff" || s == "nanf");
}

static bool isPseudoDouble(const std::string &s) {
	return (s == "-inf" || s == "+inf" || s == "inf" || s == "nan");
}

// ------------------------------------------------------------------
// 2. Print the four types
// ------------------------------------------------------------------

static void printChar(double value) {
	std::cout << "char: ";
	// nan, inf and numbers outside of the ASCII table can't be a char
	if (std::isnan(value) || value < 0 || value > 127)
		std::cout << "impossible" << std::endl;
	else if (!std::isprint(static_cast<int>(value)))
		std::cout << "Non displayable" << std::endl;
	else
		std::cout << "'" << static_cast<char>(value) << "'" << std::endl;
}

static void printInt(double value) {
	std::cout << "int: ";
	if (std::isnan(value) || value < INT_MIN || value > INT_MAX)
		std::cout << "impossible" << std::endl;
	else
		std::cout << static_cast<int>(value) << std::endl;
}

// prints a number. A whole number gets ".0" at the end (42 -> 42.0)
static void printNumber(double value) {
	if (std::isinf(value) && value > 0)
		std::cout << "+";

	if (!std::isnan(value) && !std::isinf(value) && value == std::floor(value)) {
		// std::fixed = no "e+09" notation, setprecision(1) = one digit after the dot
		std::cout << std::fixed << std::setprecision(1) << value;
		// put std::cout back to normal for the next prints
		std::cout.unsetf(std::ios::fixed);
		std::cout << std::setprecision(6);
	}
	else
		std::cout << value;
}

static void printFloat(float value) {
	std::cout << "float: ";
	printNumber(value);
	std::cout << "f" << std::endl;
}

static void printDouble(double value) {
	std::cout << "double: ";
	printNumber(value);
	std::cout << std::endl;
}

static void printImpossible() {
	std::cout << "char: impossible" << std::endl;
	std::cout << "int: impossible" << std::endl;
	std::cout << "float: impossible" << std::endl;
	std::cout << "double: impossible" << std::endl;
}

// ------------------------------------------------------------------
// 3. Convert: string -> real type -> the three other types
// ------------------------------------------------------------------

static void fromChar(char c) {
	std::cout << "char: '" << c << "'" << std::endl;
	std::cout << "int: " << static_cast<int>(c) << std::endl;
	printFloat(static_cast<float>(c));
	printDouble(static_cast<double>(c));
}

static void fromInt(int nbr) {
	printChar(static_cast<double>(nbr));
	std::cout << "int: " << nbr << std::endl;
	printFloat(static_cast<float>(nbr));
	printDouble(static_cast<double>(nbr));
}

static void fromFloat(float nbr) {
	printChar(static_cast<double>(nbr));
	printInt(static_cast<double>(nbr));
	printFloat(nbr);
	printDouble(static_cast<double>(nbr));
}

static void fromDouble(double nbr) {
	printChar(nbr);
	printInt(nbr);
	printFloat(static_cast<float>(nbr));
	printDouble(nbr);
}

void ScalarConverter::convert(const std::string &literal) {
	if (literal.empty()) {
		printImpossible();
		return;
	}

	if (isChar(literal)) {
		fromChar(literal[0]);
	}
	else if (isInt(literal)) {
		// read it as a double first, to see if it fits in an int
		double check = std::atof(literal.c_str());
		if (check < INT_MIN || check > INT_MAX)
			fromDouble(check); // too big for an int, so use it as a double
		else
			fromInt(std::atoi(literal.c_str()));
	}
	else if (isFloat(literal) || isPseudoFloat(literal)) {
		// atof stops at the 'f', so "4.2f" gives 4.2
		fromFloat(static_cast<float>(std::atof(literal.c_str())));
	}
	else if (isDouble(literal) || isPseudoDouble(literal)) {
		fromDouble(std::atof(literal.c_str()));
	}
	else {
		printImpossible();
	}
}
