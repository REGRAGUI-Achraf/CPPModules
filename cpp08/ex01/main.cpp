#include <iostream>
#include <vector>
#include <cstdlib>
#include "span.hpp"

int main()
{
	Span sp = Span(5);
    sp.addNumber(6);
    sp.addNumber(3);
    sp.addNumber(17);
    sp.addNumber(9);
    sp.addNumber(11);
    try
    {
        sp.addNumber(42);
    }
    catch (const Span::FullSpanException& e)
    {
        std::cout << "Exception: " << e.what() << std::endl;
    }

    std::cout << sp.shortestSpan() << std::endl;
    std::cout << sp.longestSpan() << std::endl;
	return 0;
}