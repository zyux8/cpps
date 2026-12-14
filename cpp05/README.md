*This project has been created as part of the 42 curriculum by ohaker.*

# C++ Module 05 - Repetition and Exceptions

## Description

This module is about exceptions (`try`, `catch`, `throw` and your own exception classes). It builds a small office world with bureaucrats, forms and an intern.

| Exercise | Program | What it does |
|---|---|---|
| `ex00` | `mommy` | `Bureaucrat` with a name and a grade from 1 (highest) to 150 (lowest). A wrong grade throws `GradeTooHighException` or `GradeTooLowException` |
| `ex01` | `maggots` | `Form` that a bureaucrat can sign with `signForm()` if the grade is high enough |
| `ex02` | `28B` | Abstract `AForm` with three real forms: `ShrubberyCreationForm`, `RobotomyRequestForm`, `PresidentialPardonForm`. A bureaucrat can execute a signed form with `executeForm()` |
| `ex03` | `Internsg` | `Intern` that creates a form from its name with `makeForm()` |

All code is written in C++98 and compiled with `c++ -Wall -Wextra -Werror -std=c++98`.

## Instructions

Each exercise has its own `Makefile` with the rules `all`, `clean`, `fclean` and `re`.

```sh
cd ex00 && make && ./mommy
cd ex01 && make && ./maggots
cd ex02 && make && ./28B        # creates the file garden_shrubbery
cd ex03 && make && ./Internsg   # creates the file home_shrubbery
```

| Form | Grade to sign | Grade to execute | Action |
|---|---|---|---|
| `ShrubberyCreationForm` | 145 | 137 | Writes ASCII trees into `<target>_shrubbery` |
| `RobotomyRequestForm` | 72 | 45 | Drilling noises, then the target is robotomized 50% of the time |
| `PresidentialPardonForm` | 25 | 5 | The target is pardoned by Zaphod Beeblebrox |

## Technical choices

- `incGrade()` makes the grade smaller (3 -> 2), because grade 1 is the highest. Going past 1 throws `GradeTooHighException`, going past 150 throws `GradeTooLowException`.
- `signForm()` and `executeForm()` catch the exception and print why it failed, so the program keeps running.
- **ex03:** `makeForm()` uses an array of form names and an array of pointers to member functions with the same order. A loop finds the name, so there is no long `if / else if` chain. An unknown name prints an error and returns `NULL`.
- The robotomy uses `std::rand()`, seeded once in `main` with `std::srand(std::time(NULL))`.

## Resources

- [cppreference - exceptions](https://en.cppreference.com/w/cpp/language/exceptions)
- [cppreference - std::exception](https://en.cppreference.com/w/cpp/error/exception)
- [cppreference - pointers to member functions](https://en.cppreference.com/w/cpp/language/pointer#Pointers_to_member_functions)

### Use of AI

An AI assistant (Claude) checked this module against the subject and fixed these points: the swapped exceptions in `incGrade()` / `decGrade()`, the default `Bureaucrat` constructor (grade was not set), the missing `signForm()` in ex01-ex03, the missing copy constructor and `operator=` in `Intern`, the error message of `makeForm()`, the seed for `std::rand()`, and a typo in "Beeblebrox". It also wrote the test `main.cpp` files and this README. The author has to understand and check all of this code before the evaluation.
