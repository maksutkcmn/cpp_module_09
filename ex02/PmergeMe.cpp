#include "PmergeMe.hpp"

PmergeMe::PmergeMe() {}

PmergeMe::PmergeMe(const PmergeMe& other) {
    (void)other;
}

PmergeMe& PmergeMe::operator=(const PmergeMe& other) {
    (void)other;
    return *this;
}

PmergeMe::~PmergeMe() {}


std::vector<std::size_t> PmergeMe::jacobsthal(std::size_t size) {

    std::vector<std::size_t> jacobsthal;
    
    std::size_t j0 = 0;
    std::size_t j1 = 1;

    if (j0 < size) {
        jacobsthal.push_back(j0);
    }
    else
        return jacobsthal;

    if (size == 1)
        return jacobsthal;

    while (true)
    {
        std::size_t next = j1 + 2 * j0;
        if (next >= size)
            break;

        jacobsthal.push_back(next);

        j0 = j1;
        j1 = next;
    }


    for (std::size_t i = 0; i < size; ++i)
    {
        bool isJacob = false;
        for (std::size_t j = 0; j < jacobsthal.size(); ++j)
        {
            if (jacobsthal[j] == i)
            {
                isJacob = true;
                break;
            }
        }

        if (!isJacob)
            jacobsthal.push_back(i);
    }

    return jacobsthal;
}

std::vector<int> PmergeMe::fordJohnsonVector(const std::vector<int>& arr) {
    if (arr.size() <= 1)
        return arr;
    
    std::vector<int> higherList;
    std::vector<int> lowerList;

    for (std::size_t i = 0; i + 1 < arr.size(); i += 2) {
        if (arr[i] > arr[i + 1]) {
            higherList.push_back(arr[i]);
            lowerList.push_back(arr[i + 1]);
        } else {
            higherList.push_back(arr[i + 1]);
            lowerList.push_back(arr[i]);
        }
    }

    if (arr.size() % 2 == 1)
        lowerList.push_back(arr[arr.size() - 1]);

    std::vector<int> sortedHigher = fordJohnsonVector(higherList);

    std::vector<std::size_t> jacobIndices = jacobsthal(lowerList.size());

    for (std::size_t j = 0; j < jacobIndices.size(); ++j) {
        if (jacobIndices[j] < lowerList.size())
            binaryInsertVector(sortedHigher, lowerList[jacobIndices[j]]);
    }
    
    return sortedHigher;
}

void PmergeMe::binaryInsertVector(std::vector<int>& sorted, int value) {
    std::size_t left = 0;
    std::size_t right = sorted.size();

    while (left < right) {
        std::size_t mid = left + (right - left) / 2;

        if (sorted[mid] < value)
            left = mid + 1;
        else
            right = mid;
    }

    sorted.insert(sorted.begin() + left, value);
}

std::vector<int> PmergeMe::sortVector(std::vector<int> data) {
    return fordJohnsonVector(data);
}

/* ------------------------------------------------------------ */

std::deque<int> PmergeMe::fordJohnsonDeque(const std::deque<int>& arr) {
    if (arr.size() <= 1)
        return arr;
    
    std::deque<int> higherList;
    std::deque<int> lowerList;

    for (std::size_t i = 0; i + 1 < arr.size(); i += 2) {
        if (arr[i] > arr[i + 1]) {
            higherList.push_back(arr[i]);
            lowerList.push_back(arr[i + 1]);
        } else {
            higherList.push_back(arr[i + 1]);
            lowerList.push_back(arr[i]);
        }
    }

    if (arr.size() % 2 == 1)
        lowerList.push_back(arr[arr.size() - 1]);

    std::deque<int> sortedHigher = fordJohnsonDeque(higherList);

    std::vector<std::size_t> jacobIndices = jacobsthal(lowerList.size());

    for (std::size_t j = 0; j < jacobIndices.size(); ++j) {
        if (jacobIndices[j] < lowerList.size())
            binaryInsertDeque(sortedHigher, lowerList[jacobIndices[j]]);
    }
    
    return sortedHigher;
}

void PmergeMe::binaryInsertDeque(std::deque<int>& sorted, int value) {
    std::size_t left = 0;
    std::size_t right = sorted.size();

    while (left < right) {
        std::size_t mid = left + (right - left) / 2;

        if (sorted[mid] < value)
            left = mid + 1;
        else
            right = mid;
    }

    sorted.insert(sorted.begin() + left, value);
}

std::deque<int> PmergeMe::sortDeque(std::deque<int> data) {
    return fordJohnsonDeque(data);
}