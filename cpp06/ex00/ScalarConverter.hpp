#ifndef SCALARCONVERTER_HPP
# define SCALARCONVERTER_HPP

# include <string>

// The subject says: only ONE static method "convert", and nobody can
// create a ScalarConverter. So everything else is private, and the helper
// functions are in ScalarConverter.cpp (not in the class).
class ScalarConverter {
	private:
		ScalarConverter();
		ScalarConverter(const ScalarConverter &other);
		ScalarConverter &operator=(const ScalarConverter &other);
		~ScalarConverter();

	public:
		static void	convert(const std::string &literal);
};

#endif
