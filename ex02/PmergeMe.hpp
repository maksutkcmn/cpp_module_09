#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <vector>
#include <deque>

class PmergeMe {
    public:
        PmergeMe();
        PmergeMe(const PmergeMe& other);
        PmergeMe& operator=(const PmergeMe& other);
        ~PmergeMe();

        std::vector<int> sortVector(std::vector<int> data);
        std::deque<int> sortDeque(std::deque<int> data);

    private:
        std::vector<int> fordJohnsonVector(const std::vector<int>& arr);
        std::deque<int> fordJohnsonDeque(const std::deque<int>& arr);

        void binaryInsertVector(std::vector<int>& sorted, int value);
        void binaryInsertDeque(std::deque<int>& sorted, int value);

        std::vector<std::size_t> jacobsthal(std::size_t size);

};

#endif
