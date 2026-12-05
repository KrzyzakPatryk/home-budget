//
// Typy błędów, dziedziczą po głównej klasie która dzieciczy po klasie std::runtime_error
//

#ifndef HOME_BUDGET_BUDGETEXCEPTIONS_HPP
#define HOME_BUDGET_BUDGETEXCEPTIONS_HPP
#include <stdexcept>

class BudgetException : public std::runtime_error
{
    public:
    using std::runtime_error::runtime_error;
};

class ValidationException : public BudgetException
{
    public:
    using BudgetException::BudgetException;
};

// class FileFormatException : public BudgetException <- na ten moment bez użytku, dopiero po v0.1.0
// {
//     public:
//     using BudgetException::BudgetException;
// };


#endif //HOME_BUDGET_BUDGETEXCEPTIONS_HPP
