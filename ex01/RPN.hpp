#ifndef RPN_HPP
#define RPN_HPP

#include <string>
#include <stdexcept>
#include <list>

class RPN
{
public:
    RPN();
    ~RPN();
    RPN(const RPN& other);
    RPN& operator=(const RPN& other);

    int evaluate(const std::string& expression);

private:
    std::list<int> _stack;

    bool isOperator(const std::string& token) const;
    bool isDigit(const std::string& token) const;
    int performOperation(int left, int right, const std::string& op) const;
};

#endif
