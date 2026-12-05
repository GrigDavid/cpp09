#include "RPN.hpp"
#include <list>

bool RPN(const std::string &input)
{
	std::stack<int, std::list<int> > exp;
	long long tmp;
	char cur;

	for (size_t i = 0; i < input.length(); i++)
	{
		cur = input[i];
		if (i % 2 == 1)
		{
			if (cur == ' ')
				continue;
			return (false);
		}
		if (cur >= '0' && cur <= '9')
			exp.push(static_cast<int>(cur - '0'));
		else
		{
			if (exp.size() == 0)
				return (false);
			tmp = exp.top();
			exp.pop();
			if (exp.size() == 0)
				return (false);
			switch(cur)
			{
				case '+':
					tmp = exp.top() + tmp;
					break ;
				case '-':
					tmp = exp.top() - tmp;
					break ;
				case '*':
					tmp = exp.top() * tmp;
					break ;
				case '/':
					if (tmp == 0)
						return (false);
					tmp = exp.top() / tmp;
					break ;
				default:
					return (false);
			}
			exp.pop();
			if (tmp > INT_MAX || tmp < INT_MIN)
				return (false);
			exp.push(static_cast<int>(tmp));
		}
	}
	if (exp.size() != 1)
		return (false);
	std::cout << exp.top() << std::endl;
	return (true);
}