#include "Span.hpp"
#include <algorithm>
#include <stdexcept>

Span::Span() : _max(0) {
}

Span::Span(unsigned int N) : _max(N) {
}

Span::Span(const Span& other) : _max(other._max), _numbers(other._numbers) {
}

Span& Span::operator=(const Span& other) {
	if (this != &other) {
		_max = other._max;
		_numbers = other._numbers;
	}
	return *this;
}

Span::~Span() {
}

void Span::addNumber(int number) {
	if (_numbers.size() >= _max)
		throw std::runtime_error("Span is full");
	_numbers.push_back(number);
}

void Span::addNumbers(std::vector<int>::iterator begin, std::vector<int>::iterator end) {
	// check first if everything fits, so we don't add only half of them
	if (_numbers.size() + (end - begin) > _max)
		throw std::runtime_error("Span is full");
	while (begin != end) {
		_numbers.push_back(*begin);
		begin++;
	}
}

// After sorting, the two closest numbers are always next to each other.
// So we only have to compare each number with the next one.
// Example: 6 3 17 9 11  ->  sorted: 3 6 9 11 17  ->  gaps: 3 3 2 6  ->  2
long Span::shortestSpan() const {
	if (_numbers.size() < 2)
		throw std::runtime_error("Not enough numbers to find a span");

	std::vector<int> sorted = _numbers;
	std::sort(sorted.begin(), sorted.end());

	long shortest = static_cast<long>(sorted[1]) - sorted[0];
	for (size_t i = 1; i + 1 < sorted.size(); i++) {
		long gap = static_cast<long>(sorted[i + 1]) - sorted[i];
		if (gap < shortest)
			shortest = gap;
	}
	return shortest;
}

// the longest span is just the biggest number minus the smallest one
long Span::longestSpan() const {
	if (_numbers.size() < 2)
		throw std::runtime_error("Not enough numbers to find a span");

	int smallest = *std::min_element(_numbers.begin(), _numbers.end());
	int biggest = *std::max_element(_numbers.begin(), _numbers.end());
	return static_cast<long>(biggest) - smallest;
}
