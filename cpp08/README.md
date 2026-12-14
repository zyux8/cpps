*This project has been created as part of the 42 curriculum by ohaker.*

# C++ Module 08 - Templated containers, iterators, algorithms

## Description

This module is about the STL containers, iterators and algorithms (`std::find`, `std::sort`, `std::min_element`, ...).

| Exercise | Program | What it does |
|---|---|---|
| `ex00` | `easyfind` | Function template that finds the first occurrence of an int in a container |
| `ex01` | `span` | `Span` class that stores up to N ints and finds the shortest and longest distance between them |
| `ex02` | `mutabo` | `MutantStack`, a `std::stack` that can be iterated |

All code is written in C++98 and compiled with `c++ -Wall -Wextra -Werror -std=c++98`.

## Instructions

Each exercise has its own `Makefile` with the rules `all`, `clean`, `fclean` and `re`.

```sh
cd ex00 && make && ./easyfind
cd ex01 && make && ./span
cd ex02 && make && ./mutabo
```

```text
$> ./span
=== test from the subject ===
2
14
...
```

## Technical choices

- **ex00:** `easyfind` uses `std::find`. If the value is not there it returns `container.end()`, like the standard containers do.
- **ex01:** `addNumber()` throws when the span is full. `addNumbers(begin, end)` adds a whole range of a `std::vector<int>` in one call, and checks first that everything fits. For `shortestSpan()` the numbers are sorted: the two closest numbers are then next to each other, so one loop is enough. `longestSpan()` is the biggest number minus the smallest. Both return a `long`, because `INT_MAX - INT_MIN` does not fit in an `int`. The test adds 10,000 random numbers.
- **ex02:** `std::stack` keeps its container in a protected member called `c`. `MutantStack` inherits from `std::stack` and returns `c.begin()` and `c.end()` as its iterators.

## Resources

- [cppreference - containers library](https://en.cppreference.com/w/cpp/container)
- [cppreference - std::find](https://en.cppreference.com/w/cpp/algorithm/find)
- [cppreference - std::sort](https://en.cppreference.com/w/cpp/algorithm/sort)
- [cppreference - std::stack](https://en.cppreference.com/w/cpp/container/stack)

### Use of AI

An AI assistant (Claude) checked this module against the subject and rewrote `Span` in ex01: `shortestSpan()` gave wrong results (for example 8 instead of 1 for `1 2 10`), `addNumber()` did not throw when full, the range function and the copy constructor were missing, and the test did not use 10,000 numbers. It also wrote this README. The author has to understand and check all of this code before the evaluation.
