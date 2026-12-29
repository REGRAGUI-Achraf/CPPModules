#include "span.hpp"

Span::Span(unsigned int N) : maxsize(N)
{
	num.reserve(N);
}

Span::Span(const Span &other) : maxsize(other.maxsize), num(other.num)
{
}

Span &Span::operator=(const Span &other)
{
	if (this != &other)
	{
		maxsize = other.maxsize;
		num = other.num;
	}
	return *this;
}

Span::~Span()
{
}

void Span::addNumber(int n)
{
	if (num.size() >= maxsize)
		throw Span::FullSpanException();
	num.push_back(n);
}

int Span::shortestSpan() const
{
	if (num.size() < 2)
		throw Span::NoSpanException();

	std::vector<int> sorted(num);
	std::sort(sorted.begin(), sorted.end());

	int shortest = sorted[1] - sorted[0];
	for (size_t i = 2; i < sorted.size(); ++i)
	{
		int diff = sorted[i] - sorted[i - 1];
		if (diff < shortest)
			shortest = diff;
	}
	return shortest;
}

int Span::longestSpan() const
{
	if (num.size() < 2)
		throw Span::NoSpanException();

	int minval = *std::min_element(num.begin(), num.end());
	int maxval = *std::max_element(num.begin(), num.end());
	return maxval - minval;
}

const char *Span::FullSpanException::what() const throw()
{
	return "Span is full";
}

const char *Span::NoSpanException::what() const throw()
{
	return "Not enough numbers to compute a span";
}