#ifndef ITER_HPP
# define ITER_HPP

# include <cstddef>

// array  = address of the first element
// length = number of elements (const, we don't change it)
// func   = function called on every element
//
// If the array is const, T becomes "const int" (for example), so func
// can only get the elements by const reference. That is how one template
// works for const and non-const arrays.
template <typename T, typename F>
void iter(T *array, const size_t length, F func) {
	for (size_t i = 0; i < length; i++)
		func(array[i]);
}

#endif
