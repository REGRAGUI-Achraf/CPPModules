#ifndef SPAN_HPP
# define SPAN_HPP

# include <vector>
# include <exception>
# include <algorithm>

class Span
{
	public:
		Span(unsigned int N);
		Span(const Span &other);
		Span &operator=(const Span &other);
		~Span();

		void addNumber(int n);

		template <typename iterator>
		void addRange(iterator begin, iterator end)
		{
			long dist = std::distance(begin, end);
			if (dist < 0 || num.size() + static_cast<size_t>(dist) > maxsize)
				throw Span::FullSpanException();
			num.insert(num.end(), begin, end);
		}

		int shortestSpan() const;
		int longestSpan() const;

		class FullSpanException : public std::exception
		{
			public:
				const char *what() const throw();
		};

		class NoSpanException : public std::exception
		{
			public:
				const char *what() const throw();
		};

	private:
		unsigned int		maxsize;
		std::vector<int>	num;
};

#endif