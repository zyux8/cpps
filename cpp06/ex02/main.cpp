#include "functions.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"
#include <iostream>
#include <cstdlib>
#include <ctime>

int main() {
	// so generate() gives different results every time we run the program
	std::srand(std::time(NULL));

	std::cout << "=== random objects ===" << std::endl;
	for (int i = 0; i < 5; i++) {
		Base *object = generate();

		std::cout << "identify(pointer):   ";
		identify(object);
		std::cout << "identify(reference): ";
		identify(*object);
		std::cout << std::endl;

		delete object;
	}

	std::cout << "=== one of each ===" << std::endl;
	A a;
	B b;
	C c;
	identify(&a);
	identify(b);
	identify(&c);
	identify(c);
	return 0;
}
