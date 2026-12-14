#include "Span.hpp"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <climits>

int main() {
	std::cout << "=== test from the subject ===" << std::endl;
	Span sp = Span(5);
	sp.addNumber(6);
	sp.addNumber(3);
	sp.addNumber(17);
	sp.addNumber(9);
	sp.addNumber(11);
	std::cout << sp.shortestSpan() << std::endl; // 2
	std::cout << sp.longestSpan() << std::endl;  // 14

	std::cout << "\n=== span is full ===" << std::endl;
	try {
		sp.addNumber(42);
	} catch (std::exception &e) {
		std::cout << "Error: " << e.what() << std::endl;
	}

	std::cout << "\n=== not enough numbers ===" << std::endl;
	Span small(3);
	try {
		std::cout << small.shortestSpan() << std::endl;
	} catch (std::exception &e) {
		std::cout << "Error (0 numbers): " << e.what() << std::endl;
	}
	small.addNumber(1);
	try {
		std::cout << small.longestSpan() << std::endl;
	} catch (std::exception &e) {
		std::cout << "Error (1 number): " << e.what() << std::endl;
	}

	std::cout << "\n=== small test: 1 2 10 ===" << std::endl;
	small.addNumber(2);
	small.addNumber(10);
	std::cout << "shortest: " << small.shortestSpan() << std::endl; // 1
	std::cout << "longest:  " << small.longestSpan() << std::endl;  // 9

	std::cout << "\n=== INT_MIN and INT_MAX ===" << std::endl;
	Span extremes(2);
	extremes.addNumber(INT_MIN);
	extremes.addNumber(INT_MAX);
	std::cout << "shortest: " << extremes.shortestSpan() << std::endl;
	std::cout << "longest:  " << extremes.longestSpan() << std::endl;

	std::cout << "\n=== copy ===" << std::endl;
	Span copy(sp);
	std::cout << "copy shortest: " << copy.shortestSpan() << std::endl;
	std::cout << "copy longest:  " << copy.longestSpan() << std::endl;

	std::cout << "\n=== 10000 random numbers with addNumbers ===" << std::endl;
	std::srand(std::time(NULL));
	std::vector<int> randoms;
	for (int i = 0; i < 10000; i++)
		randoms.push_back(std::rand());

	Span big(10000);
	big.addNumbers(randoms.begin(), randoms.end());
	std::cout << "shortest: " << big.shortestSpan() << std::endl;
	std::cout << "longest:  " << big.longestSpan() << std::endl;

	std::cout << "\n=== addNumbers with too many numbers ===" << std::endl;
	Span tooSmall(100);
	try {
		tooSmall.addNumbers(randoms.begin(), randoms.end());
	} catch (std::exception &e) {
		std::cout << "Error: " << e.what() << std::endl;
	}

	return 0;
}
