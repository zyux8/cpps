#include "iter.hpp"
#include <iostream>
#include <string>
#include <cctype>

// takes a const reference: works for const and non-const arrays
template <typename T>
void print(const T &element) {
	std::cout << element << " ";
}

// takes a non-const reference: changes the element
void addTen(int &number) {
	number += 10;
}

void makeUpper(std::string &word) {
	for (size_t i = 0; i < word.length(); i++)
		word[i] = std::toupper(word[i]);
}

int main() {
	int numbers[] = {1, 2, 3, 4, 5};
	const int constNumbers[] = {10, 20, 30};
	std::string words[] = {"hello", "42", "world"};

	std::cout << "numbers:            ";
	iter(numbers, 5, print<int>);
	std::cout << std::endl;

	iter(numbers, 5, addTen);
	std::cout << "numbers after +10:  ";
	iter(numbers, 5, print<int>);
	std::cout << std::endl;

	std::cout << "const numbers:      ";
	iter(constNumbers, 3, print<int>);
	std::cout << std::endl;
	// iter(constNumbers, 3, addTen); // does not compile: the array is const

	std::cout << "words:              ";
	iter(words, 3, print<std::string>);
	std::cout << std::endl;

	iter(words, 3, makeUpper);
	std::cout << "words after upper:  ";
	iter(words, 3, print<std::string>);
	std::cout << std::endl;

	return 0;
}
