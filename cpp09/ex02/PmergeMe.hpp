#ifndef PMERGEME_HPP
# define PMERGEME_HPP

# include <vector>
# include <deque>
# include <utility>
# include <string>
# include <iostream>
# include <cstddef>

class PmergeMe
{
	public:
		PmergeMe();
		PmergeMe(const PmergeMe &other);
		PmergeMe &operator=(const PmergeMe &other);
		~PmergeMe();

		void	run(int argc, char **argv);

	private:
		static std::vector<int>		parseArgs(int argc, char **argv);
		static std::vector<size_t>		jacobsthalOrder(size_t k);

		static std::vector<int>		sortVector(const std::vector<int> &input);
		static std::vector<size_t>		sortIndicesVector(const std::vector<int> &values);
		static void						insertIntoChainVector(std::vector<size_t> &chain,
										size_t newIdx, const std::vector<int> &values);

		static std::deque<int>			sortDeque(const std::deque<int> &input);
		static std::deque<size_t>		sortIndicesDeque(const std::deque<int> &values);
		static void						insertIntoChainDeque(std::deque<size_t> &chain,
										size_t newIdx, const std::deque<int> &values);

		template <typename Container>
		static void	printContainer(const std::string &label, const Container &c)
		{
			std::cout << label;
			for (typename Container::const_iterator it = c.begin(); it != c.end(); ++it)
				std::cout << *it << " ";
			std::cout << std::endl;
		}
};

#endif
