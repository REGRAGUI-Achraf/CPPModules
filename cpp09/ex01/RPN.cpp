#include "RPN.hpp"
#include <stack>
#include <sstream>
#include <stdexcept>
#include <cctype>

RPN::RPN() {}

RPN::RPN(const RPN &other)
{
	(void)other;
}

RPN &RPN::operator=(const RPN &other)
{
	(void)other;
	return (*this);
}

RPN::~RPN() {}

int	RPN::evaluate(const std::string &expression) const
{
	std::stack<int>		numbers;
	std::istringstream		iss(expression);
	std::string				token;

	while (iss >> token)
	{
		if (token.size() == 1 && std::isdigit(static_cast<unsigned char>(token[0])))
		{
			numbers.push(token[0] - '0');
		}
		else if (token.size() == 1 && (token[0] == '+' || token[0] == '-'
					|| token[0] == '*' || token[0] == '/'))
		{
			if (numbers.size() < 2)
				throw (std::runtime_error("Error"));

			int	b = numbers.top();
			numbers.pop();
			int	a = numbers.top();
			numbers.pop();
			int	result = 0;

			if (token[0] == '+')
				result = a + b;
			else if (token[0] == '-')
				result = a - b;
			else if (token[0] == '*')
				result = a * b;
			else if (token[0] == '/')
			{
				if (b == 0)
					throw (std::runtime_error("Error"));
				result = a / b;
			}
			numbers.push(result);
		}
		else
			throw (std::runtime_error("Error"));
	}

	if (numbers.size() != 1)
		throw (std::runtime_error("Error"));

	return (numbers.top());
}
