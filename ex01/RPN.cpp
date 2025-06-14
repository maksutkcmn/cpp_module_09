#include "RPN.hpp"
#include <sstream>
#include <iostream>
#include <cstdlib>

RPN::RPN() {}

RPN::~RPN() {}

RPN::RPN(const RPN& other) {
    this->_stack = other._stack;
}

RPN& RPN::operator=(const RPN& other) {
    if (this != &other) {
        _stack = other._stack;
    }
    return *this;
}

int RPN::evaluate(const std::string& expression)
{
    std::istringstream iss(expression);
    std::string token;

    while (iss >> token)
    {
        if (isDigit(token))
        {
            int number = std::atoi(token.c_str());
            _stack.push_back(number);
        }
        else if (isOperator(token))
        {
            if (_stack.size() < 2)
            {
                throw std::runtime_error("Error: not enough operands");
            }

            int right = _stack.back();
            _stack.pop_back();
            int left = _stack.back();
            _stack.pop_back();

            if (token == "/" && right == 0)
            {
                throw std::runtime_error("Error: division by zero");
            }

            int result = performOperation(left, right, token);
            _stack.push_back(result);
        }
        else
        {
            throw std::runtime_error("Error: invalid token");
        }
    }

    if (_stack.size() != 1)
    {
        throw std::runtime_error("Error: invalid expression");
    }

    return _stack.back();
}

bool RPN::isOperator(const std::string& token) const
{
    return (token == "+" || token == "-" || token == "*" || token == "/");
}

bool RPN::isDigit(const std::string& token) const
{
    return (token.length() == 1 && token[0] >= '0' && token[0] <= '9');
}

int RPN::performOperation(int left, int right, const std::string& op) const
{
    if (op == "+")
        return left + right;
    else if (op == "-")
        return left - right;
    else if (op == "*")
        return left * right;
    else if (op == "/")
        return left / right;
    return 0;
}
