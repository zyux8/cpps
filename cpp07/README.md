*This project has been created as part of the 42 curriculum by ohaker.*

# C++ Module 07 - C++ templates

## Description

This module is about templates: functions and classes that work with any type.

| Exercise | Program | What it does |
|---|---|---|
| `ex00` | `whatever` | Function templates `swap`, `min` and `max` |
| `ex01` | `iter` | Function template `iter` that calls a function on every element of an array (const or not) |
| `ex02` | `Array` | Class template `Array<T>` with bounds checking, deep copies and `size()` |

All code is written in C++98 and compiled with `c++ -Wall -Wextra -Werror -std=c++98`.

## Instructions

Each exercise has its own `Makefile` with the rules `all`, `clean`, `fclean` and `re`.

```sh
cd ex00 && make && ./whatever
cd ex01 && make && ./iter
cd ex02 && make && ./Array
```

## Technical choices

- **ex00:** When both values are equal, `min` and `max` return the second one, as the subject asks.
- **ex01:** `iter(T *array, const size_t length, F func)`. For a const array, `T` becomes `const int` (for example), so it works with functions that take a const reference. Functions that take a non-const reference can change the elements of a non-const array.
- **ex02:** `new T[n]()` sets every element to its default value (0 for an `int`). The copy constructor and `operator=` copy every element into new memory, so changing the copy does not change the original. `operator=` frees the old memory first. There is a const and a non-const `operator[]`, and both throw `std::exception` for an index that is out of range. The template code is in `Array.tpp`, which `Array.hpp` includes.

## Resources

- [cppreference - templates](https://en.cppreference.com/w/cpp/language/templates)
- [cppreference - function templates](https://en.cppreference.com/w/cpp/language/function_template)
- [cppreference - class templates](https://en.cppreference.com/w/cpp/language/class_template)

### Use of AI

An AI assistant (Claude) checked this module against the subject. It rewrote `iter` and its tests in ex01 (const arrays, function templates, non-const references), and fixed `Array` in ex02: `operator=` had no `return *this` and leaked the old memory, the const `operator[]` was missing, and the elements were not set to their default value. It also added tests to the ex02 `main.cpp` and wrote this README. The author has to understand and check all of this code before the evaluation.
