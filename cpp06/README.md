*This project has been created as part of the 42 curriculum by ohaker.*

# C++ Module 06 - C++ casts

## Description

This module is about the four C++ casts: `static_cast`, `reinterpret_cast`, `dynamic_cast` and `const_cast`.

| Exercise | Program | What it does | Cast used |
|---|---|---|---|
| `ex00` | `convert` | Finds the type of a literal (char, int, float or double) and prints it as all four types | `static_cast` |
| `ex01` | `Serialization` | Turns a pointer into a number (`uintptr_t`) and back, and checks it is the same pointer | `reinterpret_cast` |
| `ex02` | `Identifier` | Makes a random `A`, `B` or `C` and finds its real type without `<typeinfo>` | `dynamic_cast` |

All code is written in C++98 and compiled with `c++ -Wall -Wextra -Werror -std=c++98`.

## Instructions

Each exercise has its own `Makefile` with the rules `all`, `clean`, `fclean` and `re`.

### ex00 - Conversion of scalar types

```sh
cd ex00
make
./convert 0
./convert nan
./convert 42.0f
./convert a
```

```text
$> ./convert 42.0f
char: '*'
int: 42
float: 42.0f
double: 42.0
```

Accepted input: one character that is not a digit (`a`), an int (`-42`), a float (`4.2f`), a double (`4.2`), and the pseudo-literals `-inff +inff nanf -inf +inf nan`. Anything else prints `impossible` for all four types.

### ex01 - Serialization

```sh
cd ex01
make
./Serialization
```

### ex02 - Identify real type

```sh
cd ex02
make
./Identifier
```

## Technical choices

- **ex00:** The program first checks what the literal looks like (`isChar`, `isInt`, `isFloat`, `isDouble`), converts the string to that type, then casts it to the three other types. An int that is too big for an `int` is used as a double. Whole numbers are printed with `std::fixed` and one decimal (`42.0`), so big numbers don't show up as `2.14748e+09`. The subject says `ScalarConverter` has only one static method, so the helper functions are `static` functions in the `.cpp` file, not in the class.
- **ex01:** `Data` is a small struct with an `int`. `Serializer` has a private constructor, so it can't be created, and only two static methods: `serialize()` and `deserialize()`.
- **ex02:** `Base` has a virtual destructor, which `dynamic_cast` needs. With a pointer, `dynamic_cast` returns `NULL` for the wrong type. With a reference it throws `std::bad_cast`, which is caught as `std::exception`, so `<typeinfo>` is never included.

## Resources

- [cppreference - static_cast](https://en.cppreference.com/w/cpp/language/static_cast)
- [cppreference - reinterpret_cast](https://en.cppreference.com/w/cpp/language/reinterpret_cast)
- [cppreference - dynamic_cast](https://en.cppreference.com/w/cpp/language/dynamic_cast)
- [cppreference - std::numeric_limits](https://en.cppreference.com/w/cpp/types/numeric_limits)

### Use of AI

An AI assistant (Claude) rewrote ex00 so that it detects the type of the literal first (before, big numbers were printed like `2.14748e+09.0f` and hex input was accepted), and wrote this README. It also tested the programs with many inputs and with valgrind. ex01 and ex02 were written by the author. The author has to understand and check all of this code before the evaluation.
