#include "RPN.hpp"
#include <stdexcept>
#include <climits>

RPN::RPN() {
}

RPN::RPN(const RPN &other) {
	_numbers = other._numbers;
}

RPN &RPN::operator=(const RPN &other) {
	if (this != &other)
		_numbers = other._numbers;
	return *this;
}

RPN::~RPN() {
}

bool RPN::isOperator(char c) const {
	return (c == '+' || c == '-' || c == '*' || c == '/');
}

int RPN::applyOperator(int left, int right, char op) const {
	// calculate with a long, so we can see if the result is too big for an int
	long result;

	if (op == '+')
		result = static_cast<long>(left) + right;
	else if (op == '-')
		result = static_cast<long>(left) - right;
	else if (op == '*')
		result = static_cast<long>(left) * right;
	else {
		if (right == 0)
			throw std::runtime_error("Error"); // division by zero
		result = static_cast<long>(left) / right;
	}

	if (result > INT_MAX || result < INT_MIN)
		throw std::runtime_error("Error"); // overflow
	return static_cast<int>(result);
}

// Reverse Polish Notation:
//   a number      -> push it on the stack
//   an operator   -> take the last two numbers, calculate, push the result
// Example: "3 4 + 2 *"  ->  (3 + 4) * 2  ->  14
int RPN::calculate(const std::string &expression) {
	// start with an empty stack
	while (!_numbers.empty())
		_numbers.pop();

	for (size_t i = 0; i < expression.length(); i++) {
		char c = expression[i];

		if (c == ' ')
			continue;

		// every token is only one character long (numbers are < 10),
		// so the next character has to be a space or the end of the string
		if (i + 1 < expression.length() && expression[i + 1] != ' ')
			throw std::runtime_error("Error");

		if (c >= '0' && c <= '9') {
			_numbers.push(c - '0');
		}
		else if (isOperator(c)) {
			// an operator needs two numbers
			if (_numbers.size() < 2)
				throw std::runtime_error("Error");

			// the number on top is the RIGHT side of the operation
			int right = _numbers.top();
			_numbers.pop();
			int left = _numbers.top();
			_numbers.pop();

			_numbers.push(applyOperator(left, right, c));
		}
		else {
			// anything else (brackets, letters, ...) is not allowed
			throw std::runtime_error("Error");
		}
	}

	// in the end, only the result must be left on the stack
	if (_numbers.size() != 1)
		throw std::runtime_error("Error");
	return _numbers.top();
}
