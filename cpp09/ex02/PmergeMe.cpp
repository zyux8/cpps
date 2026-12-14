#include "PmergeMe.hpp"
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <climits>
#include <ctime>
#include <stdexcept>

PmergeMe::PmergeMe() {
}

PmergeMe::PmergeMe(const PmergeMe &other) {
	_vector = other._vector;
	_deque = other._deque;
}

PmergeMe &PmergeMe::operator=(const PmergeMe &other) {
	if (this != &other) {
		_vector = other._vector;
		_deque = other._deque;
	}
	return *this;
}

PmergeMe::~PmergeMe() {
}

// ------------------------------------------------------------------
// Helpers
// ------------------------------------------------------------------

// only digits, and not bigger than INT_MAX
bool PmergeMe::isValidNumber(const std::string &str) const {
	if (str.empty())
		return false;

	for (size_t i = 0; i < str.length(); i++) {
		if (str[i] < '0' || str[i] > '9')
			return false;
	}

	// atof returns a double, so even a very long number can't overflow here
	if (std::atof(str.c_str()) > INT_MAX)
		return false;
	return true;
}

double PmergeMe::getTimeInMicroseconds() const {
	struct timespec now;

	clock_gettime(CLOCK_MONOTONIC, &now);
	return now.tv_sec * 1000000.0 + now.tv_nsec / 1000.0;
}

// ------------------------------------------------------------------
// Main function of the program
// ------------------------------------------------------------------

void PmergeMe::run(int argc, char **argv) {
	if (argc < 2)
		throw std::runtime_error("Error");

	// 1. check all the arguments first, before printing anything
	for (int i = 1; i < argc; i++) {
		if (!isValidNumber(argv[i]))
			throw std::runtime_error("Error");
	}

	// 2. std::vector: store the numbers and sort them (both are timed)
	double start = getTimeInMicroseconds();
	_vector.clear();
	for (int i = 1; i < argc; i++)
		_vector.push_back(std::atoi(argv[i]));
	sortVector(_vector);
	double vectorTime = getTimeInMicroseconds() - start;

	// 3. std::deque: the same thing
	start = getTimeInMicroseconds();
	_deque.clear();
	for (int i = 1; i < argc; i++)
		_deque.push_back(std::atoi(argv[i]));
	sortDeque(_deque);
	double dequeTime = getTimeInMicroseconds() - start;

	// 4. print everything
	std::cout << "Before:";
	for (int i = 1; i < argc; i++)
		std::cout << " " << std::atoi(argv[i]);
	std::cout << std::endl;

	std::cout << "After: ";
	for (size_t i = 0; i < _vector.size(); i++)
		std::cout << " " << _vector[i];
	std::cout << std::endl;

	std::cout << std::fixed << std::setprecision(5);
	std::cout << "Time to process a range of " << _vector.size()
			  << " elements with std::vector : " << vectorTime << " us" << std::endl;
	std::cout << "Time to process a range of " << _deque.size()
			  << " elements with std::deque  : " << dequeTime << " us" << std::endl;
}


// ------------------------------------------------------------------
// Ford-Johnson (merge-insertion sort)
//
// 1. Put the numbers in pairs, the bigger number of each pair first.
//    With an odd amount of numbers, the last one is left over.
// 2. Sort the big numbers with this same algorithm (recursion).
// 3. The sorted big numbers are the "main chain". The partner of the
//    smallest big number is also the smallest of all, so it goes in front.
// 4. Insert the other small numbers (and the leftover) with binary search.
//    A small number is always smaller than its big partner, so we only
//    have to search the part of the main chain BEFORE its partner.
//    The order of insertion comes from the Jacobsthal numbers
//    (1, 3, 5, 11, 21, 43, ...): we insert b3 b2, then b5 b4,
//    then b11 b10 ... b6, and so on. With this order every binary search
//    is done on at most 2^n - 1 numbers, which needs at most n comparisons.
//
// Names used below (like in the book):
//   a1 a2 a3 ... = the sorted big numbers
//   b1 b2 b3 ... = their small partners (b1 goes with a1, b2 with a2, ...)
//
// The algorithm does not move the numbers themselves, it moves their
// POSITIONS (indexes). After sorting the big numbers we still have to know
// which small number belonged to which big number, and the position of a
// number never changes, even when the same value is in the list twice.
// ------------------------------------------------------------------

// ============================ std::vector ============================

void PmergeMe::sortVector(std::vector<int> &numbers) {
	// order[0] is the position of the smallest number, order[1] the next, ...
	std::vector<size_t> order = fordJohnsonVector(numbers);

	std::vector<int> sorted;
	for (size_t i = 0; i < order.size(); i++)
		sorted.push_back(numbers[order[i]]);
	numbers = sorted;
}

// where numbers[position] has to be inserted in the chain,
// only looking at chain[0] .. chain[end - 1]
size_t PmergeMe::binarySearchVector(const std::vector<int> &numbers,
		const std::vector<size_t> &chain, size_t position, size_t end) const {
	int value = numbers[position];
	size_t left = 0;
	size_t right = end;

	while (left < right) {
		size_t middle = (left + right) / 2;
		if (value < numbers[chain[middle]])
			right = middle;
		else
			left = middle + 1;
	}
	return left;
}

std::vector<size_t> PmergeMe::fordJohnsonVector(const std::vector<int> &numbers) {
	std::vector<size_t> order;

	// 0 or 1 number: already sorted
	if (numbers.size() < 2) {
		for (size_t i = 0; i < numbers.size(); i++)
			order.push_back(i);
		return order;
	}

	// --- step 1: make pairs ---
	// for pair p: bigPos[p] / smallPos[p] = position of its big / small number
	std::vector<size_t> bigPos;
	std::vector<size_t> smallPos;
	for (size_t i = 0; i + 1 < numbers.size(); i += 2) {
		if (numbers[i] > numbers[i + 1]) {
			bigPos.push_back(i);
			smallPos.push_back(i + 1);
		} else {
			bigPos.push_back(i + 1);
			smallPos.push_back(i);
		}
	}

	// --- step 2: sort the big numbers (recursion) ---
	std::vector<int> bigs;
	for (size_t p = 0; p < bigPos.size(); p++)
		bigs.push_back(numbers[bigPos[p]]);

	// pairOrder[0] = the pair with the smallest big number, pairOrder[1] = the next, ...
	std::vector<size_t> pairOrder = fordJohnsonVector(bigs);

	// a[k - 1] = position of a(k), b[k - 1] = position of b(k)
	std::vector<size_t> a;
	std::vector<size_t> b;
	for (size_t k = 0; k < pairOrder.size(); k++) {
		a.push_back(bigPos[pairOrder[k]]);
		b.push_back(smallPos[pairOrder[k]]);
	}
	// the leftover is one more "b" at the end, without a partner
	if (numbers.size() % 2 == 1)
		b.push_back(numbers.size() - 1);

	// --- step 3: main chain = b1 a1 a2 a3 ... ---
	std::vector<size_t> mainChain;
	mainChain.push_back(b[0]);
	for (size_t k = 0; k < a.size(); k++)
		mainChain.push_back(a[k]);

	// --- step 4: insert b2, b3, ... in Jacobsthal order ---
	size_t previous = 1; // b1 is already in the main chain
	size_t current = 3;  // next Jacobsthal number

	while (previous < b.size()) {
		size_t top = current;
		if (top > b.size())
			top = b.size();

		// When this group starts, a(top) is at position (previous + top - 1):
		// in front of it are b1 .. b(previous) and a1 .. a(top - 1).
		// The other a(k) of this group are further left, and each one can
		// only be pushed to the right by the b's we insert before it.
		// So a(k) is never after this position, and we search in front of it.
		// (Numbers between a(k) and this position are all >= b(k), so the
		// binary search still finds the right place.)
		// For the leftover (no partner) this is the end of the main chain.
		size_t end = previous + top - 1;

		// insert b(top), b(top - 1), ..., b(previous + 1)
		for (size_t k = top; k > previous; k--) {
			size_t position = binarySearchVector(numbers, mainChain, b[k - 1], end);
			mainChain.insert(mainChain.begin() + position, b[k - 1]);
		}

		// next Jacobsthal number: J(n) = J(n - 1) + 2 * J(n - 2)
		size_t next = current + 2 * previous;
		previous = current;
		current = next;
	}

	return mainChain;
}

// ============================ std::deque =============================

void PmergeMe::sortDeque(std::deque<int> &numbers) {
	// order[0] is the position of the smallest number, order[1] the next, ...
	std::deque<size_t> order = fordJohnsonDeque(numbers);

	std::deque<int> sorted;
	for (size_t i = 0; i < order.size(); i++)
		sorted.push_back(numbers[order[i]]);
	numbers = sorted;
}

// where numbers[position] has to be inserted in the chain,
// only looking at chain[0] .. chain[end - 1]
size_t PmergeMe::binarySearchDeque(const std::deque<int> &numbers,
		const std::deque<size_t> &chain, size_t position, size_t end) const {
	int value = numbers[position];
	size_t left = 0;
	size_t right = end;

	while (left < right) {
		size_t middle = (left + right) / 2;
		if (value < numbers[chain[middle]])
			right = middle;
		else
			left = middle + 1;
	}
	return left;
}

std::deque<size_t> PmergeMe::fordJohnsonDeque(const std::deque<int> &numbers) {
	std::deque<size_t> order;

	// 0 or 1 number: already sorted
	if (numbers.size() < 2) {
		for (size_t i = 0; i < numbers.size(); i++)
			order.push_back(i);
		return order;
	}

	// --- step 1: make pairs ---
	// for pair p: bigPos[p] / smallPos[p] = position of its big / small number
	std::deque<size_t> bigPos;
	std::deque<size_t> smallPos;
	for (size_t i = 0; i + 1 < numbers.size(); i += 2) {
		if (numbers[i] > numbers[i + 1]) {
			bigPos.push_back(i);
			smallPos.push_back(i + 1);
		} else {
			bigPos.push_back(i + 1);
			smallPos.push_back(i);
		}
	}

	// --- step 2: sort the big numbers (recursion) ---
	std::deque<int> bigs;
	for (size_t p = 0; p < bigPos.size(); p++)
		bigs.push_back(numbers[bigPos[p]]);

	// pairOrder[0] = the pair with the smallest big number, pairOrder[1] = the next, ...
	std::deque<size_t> pairOrder = fordJohnsonDeque(bigs);

	// a[k - 1] = position of a(k), b[k - 1] = position of b(k)
	std::deque<size_t> a;
	std::deque<size_t> b;
	for (size_t k = 0; k < pairOrder.size(); k++) {
		a.push_back(bigPos[pairOrder[k]]);
		b.push_back(smallPos[pairOrder[k]]);
	}
	// the leftover is one more "b" at the end, without a partner
	if (numbers.size() % 2 == 1)
		b.push_back(numbers.size() - 1);

	// --- step 3: main chain = b1 a1 a2 a3 ... ---
	std::deque<size_t> mainChain;
	mainChain.push_back(b[0]);
	for (size_t k = 0; k < a.size(); k++)
		mainChain.push_back(a[k]);

	// --- step 4: insert b2, b3, ... in Jacobsthal order ---
	size_t previous = 1; // b1 is already in the main chain
	size_t current = 3;  // next Jacobsthal number

	while (previous < b.size()) {
		size_t top = current;
		if (top > b.size())
			top = b.size();

		// search range for this group: see the explanation in fordJohnsonVector
		size_t end = previous + top - 1;

		// insert b(top), b(top - 1), ..., b(previous + 1)
		for (size_t k = top; k > previous; k--) {
			size_t position = binarySearchDeque(numbers, mainChain, b[k - 1], end);
			mainChain.insert(mainChain.begin() + position, b[k - 1]);
		}

		// next Jacobsthal number: J(n) = J(n - 1) + 2 * J(n - 2)
		size_t next = current + 2 * previous;
		previous = current;
		current = next;
	}

	return mainChain;
}
