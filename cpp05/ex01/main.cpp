#include "Bureaucrat.hpp"
#include "Form.hpp"

int main() {
	std::cout << "=== invalid forms ===" << std::endl;
	try {
		Form tooHigh("TooHigh", 0, 50);
	} catch (std::exception &e) {
		std::cout << "Error: " << e.what() << std::endl;
	}
	try {
		Form tooLow("TooLow", 50, 151);
	} catch (std::exception &e) {
		std::cout << "Error: " << e.what() << std::endl;
	}

	std::cout << "\n=== signing ===" << std::endl;
	Bureaucrat boss("Boss", 1);
	Bureaucrat clerk("Clerk", 100);
	Form tax("TaxForm", 50, 25);

	std::cout << tax << std::endl;

	clerk.signForm(tax); // grade 100 is too low for 50
	std::cout << tax << std::endl;

	boss.signForm(tax);  // grade 1 is high enough
	std::cout << tax << std::endl;

	boss.signForm(tax);  // already signed

	std::cout << "\n=== exactly the needed grade ===" << std::endl;
	Bureaucrat middle("Middle", 50);
	Form visa("Visa", 50, 50);
	middle.signForm(visa);
	std::cout << visa << std::endl;

	return 0;
}
