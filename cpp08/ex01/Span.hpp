#pragma once

# include <vector>

class Span {
	private:
		unsigned int		_max;     // how many numbers we can store
		std::vector<int>	_numbers;
	public:
		Span();
		Span(unsigned int N);
		Span(const Span& other);
		Span& operator=(const Span& other);
		~Span();

		void addNumber(int number);
		// add many numbers in one call, from a range of iterators
		void addNumbers(std::vector<int>::iterator begin, std::vector<int>::iterator end);

		// long, because INT_MAX - INT_MIN does not fit in an int
		long shortestSpan() const;
		long longestSpan() const;
};
