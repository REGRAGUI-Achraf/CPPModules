#include "PmergeMe.hpp"
#include <sstream>
#include <stdexcept>
#include <cstdlib>
#include <cctype>
#include <iomanip>
#include <sys/time.h>

PmergeMe::PmergeMe() {}

PmergeMe::PmergeMe(const PmergeMe &other)
{
	(void)other;
}

PmergeMe &PmergeMe::operator=(const PmergeMe &other)
{
	(void)other;
	return (*this);
}

PmergeMe::~PmergeMe() {}

static double	nowMicroseconds()
{
	struct timeval	tv;
	gettimeofday(&tv, NULL);
	return (static_cast<double>(tv.tv_sec) * 1000000.0
		+ static_cast<double>(tv.tv_usec));
}

std::vector<int>	PmergeMe::parseArgs(int argc, char **argv)
{
	std::vector<int>	result;

	if (argc < 2)
		throw (std::runtime_error("Error"));
	for (int i = 1; i < argc; ++i)
	{
		std::string	token(argv[i]);
		if (token.empty())
			throw (std::runtime_error("Error"));
		for (size_t j = 0; j < token.size(); ++j)
		{
			if (!std::isdigit(static_cast<unsigned char>(token[j])))
				throw (std::runtime_error("Error"));
		}
		char	*end;
		long	value = std::strtol(token.c_str(), &end, 10);
		if (*end != '\0' || value < 0 || value > 2147483647L)
			throw (std::runtime_error("Error"));
		result.push_back(static_cast<int>(value));
	}
	return (result);
}

std::vector<size_t>	PmergeMe::jacobsthalOrder(size_t k)
{
	std::vector<size_t>	result;

	if (k < 2)
		return (result);

	std::vector<size_t>	jac;
	jac.push_back(0);
	jac.push_back(1);
	while (jac.back() < k)
		jac.push_back(jac[jac.size() - 1] + 2 * jac[jac.size() - 2]);

	size_t	prev = 1;
	for (size_t g = 2; g < jac.size(); ++g)
	{
		size_t	cur = jac[g];
		if (cur > k)
			cur = k;
		for (size_t i = cur; i > prev; --i)
			result.push_back(i);
		prev = cur;
		if (cur >= k)
			break ;
	}
	return (result);
}

void	PmergeMe::insertIntoChainVector(std::vector<size_t> &chain, size_t newIdx,
	const std::vector<int> &values)
{
	int		value = values[newIdx];
	size_t	lo = 0;
	size_t	hi = chain.size();

	while (lo < hi)
	{
		size_t	mid = lo + (hi - lo) / 2;
		if (values[chain[mid]] < value)
			lo = mid + 1;
		else
			hi = mid;
	}
	chain.insert(chain.begin() + lo, newIdx);
}

std::vector<size_t>	PmergeMe::sortIndicesVector(const std::vector<int> &values)
{
	size_t	n = values.size();
	std::vector<size_t>	idx(n);
	for (size_t i = 0; i < n; ++i)
		idx[i] = i;
	if (n <= 1)
		return (idx);

	bool	hasStray = (n % 2 == 1);
	size_t	strayIdx = 0;
	if (hasStray)
	{
		strayIdx = idx.back();
		idx.pop_back();
	}

	std::vector<std::pair<size_t, size_t> >	pairs;
	for (size_t i = 0; i < idx.size(); i += 2)
	{
		size_t	i1 = idx[i];
		size_t	i2 = idx[i + 1];
		if (values[i1] < values[i2])
			pairs.push_back(std::make_pair(i2, i1));
		else
			pairs.push_back(std::make_pair(i1, i2));
	}

	std::vector<int>	largerValues;
	for (size_t i = 0; i < pairs.size(); ++i)
		largerValues.push_back(values[pairs[i].first]);

	std::vector<size_t>	order = sortIndicesVector(largerValues);

	std::vector<size_t>	chain;
	size_t	firstPairIdx = order[0];
	chain.push_back(pairs[firstPairIdx].second);
	chain.push_back(pairs[firstPairIdx].first);
	for (size_t i = 1; i < order.size(); ++i)
		chain.push_back(pairs[order[i]].first);

	std::vector<size_t>	insertOrder = jacobsthalOrder(order.size());
	for (size_t t = 0; t < insertOrder.size(); ++t)
	{
		size_t	pos = insertOrder[t];
		size_t	pairIdx = order[pos - 1];
		size_t	smallerIdx = pairs[pairIdx].second;
		insertIntoChainVector(chain, smallerIdx, values);
	}

	if (hasStray)
		insertIntoChainVector(chain, strayIdx, values);

	return (chain);
}

std::vector<int>	PmergeMe::sortVector(const std::vector<int> &input)
{
	if (input.size() <= 1)
		return (input);
	std::vector<size_t>	order = sortIndicesVector(input);
	std::vector<int>		result;
	result.reserve(input.size());
	for (size_t i = 0; i < order.size(); ++i)
		result.push_back(input[order[i]]);
	return (result);
}

void	PmergeMe::insertIntoChainDeque(std::deque<size_t> &chain, size_t newIdx,
	const std::deque<int> &values)
{
	int		value = values[newIdx];
	size_t	lo = 0;
	size_t	hi = chain.size();

	while (lo < hi)
	{
		size_t	mid = lo + (hi - lo) / 2;
		if (values[chain[mid]] < value)
			lo = mid + 1;
		else
			hi = mid;
	}
	chain.insert(chain.begin() + lo, newIdx);
}

std::deque<size_t>	PmergeMe::sortIndicesDeque(const std::deque<int> &values)
{
	size_t	n = values.size();
	std::deque<size_t>	idx(n);
	for (size_t i = 0; i < n; ++i)
		idx[i] = i;
	if (n <= 1)
		return (idx);

	bool	hasStray = (n % 2 == 1);
	size_t	strayIdx = 0;
	if (hasStray)
	{
		strayIdx = idx.back();
		idx.pop_back();
	}

	std::deque<std::pair<size_t, size_t> >	pairs;
	for (size_t i = 0; i < idx.size(); i += 2)
	{
		size_t	i1 = idx[i];
		size_t	i2 = idx[i + 1];
		if (values[i1] < values[i2])
			pairs.push_back(std::make_pair(i2, i1));
		else
			pairs.push_back(std::make_pair(i1, i2));
	}

	std::deque<int>	largerValues;
	for (size_t i = 0; i < pairs.size(); ++i)
		largerValues.push_back(values[pairs[i].first]);

	std::deque<size_t>	order = sortIndicesDeque(largerValues);

	std::deque<size_t>	chain;
	size_t	firstPairIdx = order[0];
	chain.push_back(pairs[firstPairIdx].second);
	chain.push_back(pairs[firstPairIdx].first);
	for (size_t i = 1; i < order.size(); ++i)
		chain.push_back(pairs[order[i]].first);

	std::vector<size_t>	insertOrder = jacobsthalOrder(order.size());
	for (size_t t = 0; t < insertOrder.size(); ++t)
	{
		size_t	pos = insertOrder[t];
		size_t	pairIdx = order[pos - 1];
		size_t	smallerIdx = pairs[pairIdx].second;
		insertIntoChainDeque(chain, smallerIdx, values);
	}

	if (hasStray)
		insertIntoChainDeque(chain, strayIdx, values);

	return (chain);
}

std::deque<int>	PmergeMe::sortDeque(const std::deque<int> &input)
{
	if (input.size() <= 1)
		return (input);
	std::deque<size_t>	order = sortIndicesDeque(input);
	std::deque<int>		result;
	for (size_t i = 0; i < order.size(); ++i)
		result.push_back(input[order[i]]);
	return (result);
}


void	PmergeMe::run(int argc, char **argv)
{
	std::vector<int>	input = parseArgs(argc, argv);

	printContainer("Before: ", input);

	std::deque<int>	inputDeque(input.begin(), input.end());

	double	t1 = nowMicroseconds();
	std::vector<int>	sortedVec = sortVector(input);
	double	t2 = nowMicroseconds();

	double	t3 = nowMicroseconds();
	std::deque<int>	sortedDeq = sortDeque(inputDeque);
	double	t4 = nowMicroseconds();

	(void)sortedDeq;
	printContainer("After:  ", sortedVec);

	std::cout << std::fixed << std::setprecision(5);
	std::cout << "Time to process a range of " << input.size()
		<< " elements with std::vector : " << (t2 - t1) << " us" << std::endl;
	std::cout << "Time to process a range of " << input.size()
		<< " elements with std::deque  : " << (t4 - t3) << " us" << std::endl;
}
