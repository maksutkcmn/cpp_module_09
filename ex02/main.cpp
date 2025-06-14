#include "PmergeMe.hpp"
#include <cstdlib>
#include <iostream>
#include <time.h>

bool inputChecker(const std::string& str) {
    if (str.empty() || str[0] == '-') 
        return false;
    for (std::size_t i = 0; i < str.length(); ++i) {
        if (!isdigit(str[i]))
            return false;
    }
    int val = std::atoi(str.c_str());
    return val >= 0;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Error: No arguments provided." << std::endl;
        return 1;
    }

    std::vector<int> vecInput;
    std::deque<int> deqInput;

    for (int i = 1; i < argc; ++i) {
        std::string arg(argv[i]);
        if (inputChecker(arg) == false) {
            std::cerr << "Error: Invalid input"<< std::endl;
            return 1;
        }
        int value = std::atoi(argv[i]);
        vecInput.push_back(value);
        deqInput.push_back(value);
    }

    PmergeMe pmergeMe;
    
    std::cout << "Before: ";
    for (size_t i = 0; i < vecInput.size(); ++i) {
        std::cout << vecInput[i] << " ";
    }
    std::cout << std::endl;

    clock_t startVec = clock();
    std::vector<int> sortedVector = pmergeMe.sortVector(vecInput);
    clock_t endVec = clock();

    std::cout << "After: ";
    for (size_t i = 0; i < sortedVector.size(); ++i) {
        std::cout << sortedVector[i] << " ";
    }
    std::cout << std::endl;

    clock_t startDeq = clock();
    pmergeMe.sortDeque(deqInput);
    clock_t endDeq = clock();

    std::cout << "Time to process a range of " << vecInput.size() << " elements with std::vector: "
              << static_cast<double>(endVec - startVec) / CLOCKS_PER_SEC * 1000 << " ms" << std::endl;
    std::cout << "Time to process a range of " << deqInput.size() << " elements with std::deque: "
              << static_cast<double>(endDeq - startDeq) / CLOCKS_PER_SEC * 1000 << " ms" << std::endl;

    return 0;
}