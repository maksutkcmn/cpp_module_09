#include "BitcoinExchange.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <iomanip>
#include <cctype>

BitcoinExchange::BitcoinExchange() {}

BitcoinExchange::BitcoinExchange(const BitcoinExchange& other) {
    this->_rateMap = other._rateMap;
}

BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange& other) {
    if (this != &other) {
        this->_rateMap = other._rateMap;
    }
    return *this;
}

BitcoinExchange::~BitcoinExchange() {}

void BitcoinExchange::loadDatabase(const std::string& filename) {
    std::ifstream file(filename.c_str());
    if (!file.is_open()) {
        std::cerr << "Error: could not open database file." << std::endl;
        return;
    }

    std::string line;

    std::getline(file, line);

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string date, rateStr;
            if (!std::getline(ss, date, ',') || !std::getline(ss, rateStr))
                continue;

        date = trim(date);
        double rate = std::atof(rateStr.c_str());

        if (isValidDate(date)) {
            _rateMap[date] = rate;
        }
    }

    file.close();
}

void BitcoinExchange::processInputFile(const std::string& filename) {
    std::ifstream file(filename.c_str());
    if (!file.is_open()) {
        std::cerr << "Error: could not open file." << std::endl;
        return;
    }

    std::string line;
    std::getline(file, line);

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string date, valueStr;

        if (!std::getline(ss, date, '|') || !std::getline(ss, valueStr)) {
            std::cerr << "Error: bad input => " << line << std::endl;
            continue;
        }

        date = trim(date);
        valueStr = trim(valueStr);

        double value;
        if (!isValidDate(date)) {
            std::cerr << "Error: bad input => " << date << std::endl;
            continue;
        }

        if (!isValidValue(valueStr, value)) {
            continue;
        }

        std::map<std::string, double>::const_iterator it = getClosestDate(date);
        if (it == _rateMap.end()) {
            std::cerr << "Error: no exchange rate available for date " << date << std::endl;
            continue;
        }

        double result = value * it->second;
        std::cout << date << " => " << value << " = " << std::fixed << std::setprecision(2) << result << std::endl;
    }

    file.close();
}

std::map<std::string, double>::const_iterator BitcoinExchange::getClosestDate(const std::string& date) const {
    std::map<std::string, double>::const_iterator it = _rateMap.lower_bound(date);
    if (it != _rateMap.end() && it->first == date)
        return it;
    if (it == _rateMap.begin())
        return _rateMap.end();
    return --it;
}

bool BitcoinExchange::isValidDate(const std::string& date) const {
    if (date.length() != 10 || date[4] != '-' || date[7] != '-')
        return false;
    for (size_t i = 0; i < date.length(); ++i) {
        if (i == 4 || i == 7)
            continue;
        if (!std::isdigit(date[i]))
            return false;
    }
    return true;
}

bool BitcoinExchange::isValidValue(const std::string& valueStr, double& value) const {
    std::stringstream ss(valueStr);
    ss >> value;
    if (ss.fail() || !ss.eof()) {
        std::cerr << "Error: bad input => " << valueStr << std::endl;
        return false;
    }
    if (value < 0.0) {
        std::cerr << "Error: not a positive number." << std::endl;
        return false;
    }
    if (value > 1000.0) {
        std::cerr << "Error: too large a number." << std::endl;
        return false;
    }
    return true;    
}

std::string BitcoinExchange::trim(const std::string& str) const {
    size_t start = 0;
    while (start < str.length() && std::isspace(str[start]))
        ++start;
    size_t end = str.length();
    while (end > start && std::isspace(str[end - 1]))
        --end;
    return str.substr(start, end - start);
}
