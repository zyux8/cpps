#include "Bureaucrat.hpp"

int main() {
	std::cout << "=== valid bureaucrat ===" << std::endl;
	try {
		Bureaucrat bob("Bob", 3);
		std::cout << bob << std::endl;
		bob.incGrade(); // 3 -> 2
		std::cout << bob << std::endl;
		bob.decGrade(); // 2 -> 3
		std::cout << bob << std::endl;
	} catch (std::exception &e) {
		std::cout << "Error: " << e.what() << std::endl;
	}

	std::cout << "\n=== grade 0 at construction (too high) ===" << std::endl;
	try {
		Bureaucrat tooHigh("TooHigh", 0);
		std::cout << tooHigh << std::endl; // never printed
	} catch (std::exception &e) {
		std::cout << "Error: " << e.what() << std::endl;
	}

	std::cout << "\n=== grade 151 at construction (too low) ===" << std::endl;
	try {
		Bureaucrat tooLow("TooLow", 151);
		std::cout << tooLow << std::endl; // never printed
	} catch (std::exception &e) {
		std::cout << "Error: " << e.what() << std::endl;
	}

	std::cout << "\n=== increment a grade 1 ===" << std::endl;
	try {
		Bureaucrat boss("Boss", 1);
		std::cout << boss << std::endl;
		boss.incGrade();
		std::cout << boss << std::endl; // never printed
	} catch (std::exception &e) {
		std::cout << "Error: " << e.what() << std::endl;
	}

	std::cout << "\n=== decrement a grade 150 ===" << std::endl;
	try {
		Bureaucrat intern("Intern", 150);
		std::cout << intern << std::endl;
		intern.decGrade();
		std::cout << intern << std::endl; // never printed
	} catch (std::exception &e) {
		std::cout << "Error: " << e.what() << std::endl;
	}

	std::cout << "\n=== copy ===" << std::endl;
	Bureaucrat original("Original", 42);
	Bureaucrat copy(original);
	std::cout << copy << std::endl;

	return 0;
}
