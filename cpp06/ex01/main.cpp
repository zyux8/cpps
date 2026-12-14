#include "Serializer.hpp"
#include <iostream>

int main() {
	Data data;
	data.number = 42;
	data.name = "Marvin";

	Data *original = &data;

	// 1. pointer -> number
	uintptr_t raw = Serializer::serialize(original);

	// 2. number -> pointer again
	Data *result = Serializer::deserialize(raw);

	std::cout << "original pointer: " << original << std::endl;
	std::cout << "serialized value: " << raw << std::endl;
	std::cout << "result pointer:   " << result << std::endl;

	if (result == original)
		std::cout << "OK: the pointers are the same" << std::endl;
	else
		std::cout << "KO: the pointers are different" << std::endl;

	// we can use the result pointer like the original one
	std::cout << "data: number = " << result->number
			  << ", name = " << result->name << std::endl;
	return 0;
}
