#ifndef HOME_BUDGET_TRANSACTION_HPP
#define HOME_BUDGET_TRANSACTION_HPP
#include <string>
#include "domain/Money.hpp"

enum class TransactionType {
    Income,  // Przychód
    Expense  // Wydatek
};

class Transaction
{
private:
    int id_;
    Money amount_;
    TransactionType type_;
    std::string category_;
    std::string date_;        // Format RRRR-MM-DD
    std::string description_;

public:
    Transaction(int id, Money amount, TransactionType type, const std::string& category, const std::string& date, const std::string& description);

    int getId() const;
    Money getAmount() const;
    TransactionType getType() const;
    const std::string& getCategory() const;
    const std::string& getDate() const;
    const std::string& getDescription() const;
};


#endif //HOME_BUDGET_TRANSACTION_HPP
