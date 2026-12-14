#ifndef RPN_HPP
# define RPN_HPP

# include <string>
# include <stack>
# include <list>

class RPN {
	private:
		// std::stack uses a std::deque inside by default.
		// I tell it to use a std::list instead, so that std::deque
		// is still allowed in ex02.
		std::stack<int, std::list<int> >	_numbers;

		bool	isOperator(char c) const;
		int		applyOperator(int left, int right, char op) const;

	public:
		RPN();
		RPN(const RPN &other);
		RPN &operator=(const RPN &other);
		~RPN();

		int		calculate(const std::string &expression);
};

#endif
