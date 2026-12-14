#ifndef PMERGEME_HPP
# define PMERGEME_HPP

# include <vector>
# include <deque>
# include <string>

class PmergeMe {
	private:
		std::vector<int>	_vector;
		std::deque<int>		_deque;

		bool	isValidNumber(const std::string &str) const;
		double	getTimeInMicroseconds() const;

		// Ford-Johnson for std::vector
		void				sortVector(std::vector<int> &numbers);
		std::vector<size_t>	fordJohnsonVector(const std::vector<int> &numbers);
		size_t				binarySearchVector(const std::vector<int> &numbers,
								const std::vector<size_t> &chain, size_t position, size_t end) const;

		// Ford-Johnson for std::deque
		void				sortDeque(std::deque<int> &numbers);
		std::deque<size_t>	fordJohnsonDeque(const std::deque<int> &numbers);
		size_t				binarySearchDeque(const std::deque<int> &numbers,
								const std::deque<size_t> &chain, size_t position, size_t end) const;

	public:
		PmergeMe();
		PmergeMe(const PmergeMe &other);
		PmergeMe &operator=(const PmergeMe &other);
		~PmergeMe();

		void	run(int argc, char **argv);
};

#endif
