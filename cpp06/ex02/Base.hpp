#ifndef BASE_HPP
# define BASE_HPP

// Base only has a virtual destructor.
// "virtual" is important: without a virtual function dynamic_cast does not work.
class Base {
	public:
		virtual ~Base();
};

#endif
