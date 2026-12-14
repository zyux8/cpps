#include "functions.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"
#include <iostream>
#include <cstdlib>
#include <exception>

// makes a random A, B or C (std::srand is called once in main)
Base *generate(void) {
	int random = std::rand() % 3;

	if (random == 0) {
		std::cout << "generate: made an A" << std::endl;
		return new A();
	}
	if (random == 1) {
		std::cout << "generate: made a B" << std::endl;
		return new B();
	}
	std::cout << "generate: made a C" << std::endl;
	return new C();
}

// with a POINTER, dynamic_cast returns NULL if the object is not that type
void identify(Base *p) {
	if (dynamic_cast<A *>(p) != NULL)
		std::cout << "A" << std::endl;
	else if (dynamic_cast<B *>(p) != NULL)
		std::cout << "B" << std::endl;
	else if (dynamic_cast<C *>(p) != NULL)
		std::cout << "C" << std::endl;
	else
		std::cout << "unknown type" << std::endl;
}

// with a REFERENCE there is no NULL, so dynamic_cast throws an exception
// (std::bad_cast) if the object is not that type. We just try A, then B, then C.
void identify(Base &p) {
	try {
		A &a = dynamic_cast<A &>(p);
		(void)a;
		std::cout << "A" << std::endl;
		return;
	} catch (std::exception &e) {
	}

	try {
		B &b = dynamic_cast<B &>(p);
		(void)b;
		std::cout << "B" << std::endl;
		return;
	} catch (std::exception &e) {
	}

	try {
		C &c = dynamic_cast<C &>(p);
		(void)c;
		std::cout << "C" << std::endl;
		return;
	} catch (std::exception &e) {
	}

	std::cout << "unknown type" << std::endl;
}
