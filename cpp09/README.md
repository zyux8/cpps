*This project has been created as part of the 42 curriculum by ohaker.*

# C++ Module 09 - STL

## Description

The last C++ module is about the containers and algorithms of the Standard Template Library (STL). Each exercise is a small program that has to use STL containers, and a container used in one exercise cannot be used again in the next ones.

| Exercise | Program | What it does | Container(s) |
|---|---|---|---|
| `ex00` | `btc` | Prints the value of an amount of bitcoin on a given date, using a price database (`data.csv`) | `std::map` |
| `ex01` | `RPN` | Calculates a math expression written in Reverse Polish Notation | `std::stack` (on top of a `std::list`) |
| `ex02` | `PmergeMe` | Sorts positive integers with the Ford-Johnson merge-insertion sort and compares the time with two containers | `std::vector` and `std::deque` |

All code is written in C++98 and compiled with `c++ -Wall -Wextra -Werror -std=c++98`.

## Instructions

Each exercise has its own `Makefile` with the rules `all`, `clean`, `fclean` and `re`.

### ex00 - Bitcoin Exchange

```sh
cd ex00
make
./btc input.txt
```

`btc` reads `data.csv` from the current directory, so run it from inside `ex00`. Every line of the input file must look like `date | value`, where the date is `Year-Month-Day` and the value is a number between 0 and 1000. If the date is not in the database, the closest earlier date is used.

```text
$> ./btc input.txt
2011-01-03 => 3 = 0.9
2011-01-03 => 2 = 0.6
2011-01-03 => 1 = 0.3
2011-01-03 => 1.2 = 0.36
2011-01-09 => 1 = 0.32
Error: not a positive number.
Error: bad input => 2001-42-42
2012-01-11 => 1 = 7.1
Error: too large a number.
```

### ex01 - Reverse Polish Notation

```sh
cd ex01
make
./RPN "8 9 * 9 - 9 - 9 - 4 - 1 +"    # 42
./RPN "7 7 * 7 -"                    # 42
./RPN "1 2 * 2 / 2 * 2 4 - +"        # 0
./RPN "(1 + 1)"                      # Error
```

Numbers are single digits (0-9), tokens are separated by spaces, and the operators are `+ - * /`. Errors (wrong token, missing numbers, division by zero, int overflow) print `Error` on the standard error.

### ex02 - PmergeMe

```sh
cd ex02
make
./PmergeMe 3 5 9 7 4
./PmergeMe `shuf -i 1-100000 -n 3000 | tr "\n" " "`
```

```text
$> ./PmergeMe 3 5 9 7 4
Before: 3 5 9 7 4
After:  3 4 5 7 9
Time to process a range of 5 elements with std::vector : 20.26100 us
Time to process a range of 5 elements with std::deque  : 20.42000 us
```

Every argument must be one integer from 0 to 2147483647 (duplicates are allowed). Anything else prints `Error` on the standard error. The time includes storing the numbers in the container and sorting them.

## Technical choices

- **ex00:** `std::map` keeps the dates sorted, so `lower_bound` finds the date, and the element before it is the closest earlier date. Dates are checked for real calendar values, including leap years. A date earlier than the first one in the database prints an error.
- **ex01:** `std::stack` uses a `std::deque` inside by default. Here it uses a `std::list` instead, so `std::deque` is still free for ex02.
- **ex02:** The Ford-Johnson algorithm is written once for `std::vector` and once for `std::deque` (no generic template), as the subject recommends:
  1. Make pairs and put the bigger number of each pair first.
  2. Sort the big numbers recursively with the same algorithm.
  3. Build the main chain: the partner of the smallest big number, then all the big numbers.
  4. Insert the remaining small numbers with binary search in Jacobsthal order (b3 b2, b5 b4, b11 ... b6, ...). Each search only covers the part of the chain in front of the partner.

  The algorithm sorts positions (indexes) instead of values, so it always knows which small number belongs to which big number, even with duplicate values. In testing, the worst-case number of comparisons was exactly the Ford-Johnson bound (for example, 66 comparisons for 21 numbers).
- **ex02 input:** 0 is accepted, because "positive" in the original French subject ("positif") includes 0.

## Resources

- [cppreference - containers library](https://en.cppreference.com/w/cpp/container) (`std::map`, `std::stack`, `std::list`, `std::vector`, `std::deque`)
- Donald E. Knuth, *The Art of Computer Programming, Vol. 3: Sorting and Searching*, section 5.3.1, "Merge insertion" (p. 184)
- L. R. Ford Jr. and S. M. Johnson, "A Tournament Problem", *The American Mathematical Monthly*, 66(5), 1959
- [Wikipedia - Merge-insertion sort](https://en.wikipedia.org/wiki/Merge-insertion_sort)
- [Wikipedia - Jacobsthal number](https://en.wikipedia.org/wiki/Jacobsthal_number)
- [OEIS A001768 - comparisons needed by merge insertion](https://oeis.org/A001768)
- [Wikipedia - Reverse Polish notation](https://en.wikipedia.org/wiki/Reverse_Polish_notation)

### Use of AI

An AI assistant (Claude) wrote the code for all three exercises, the Makefiles, the example `input.txt` and this README, based on the subject. It also tested the programs: the subject's example outputs, error cases, memory leaks with valgrind, and Ford-Johnson comparison counts. The author has to understand and check all of this code before the evaluation.
