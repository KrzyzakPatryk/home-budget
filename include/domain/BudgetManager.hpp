//
// Created by szymc on 04.12.2026.
//

#ifndef HOME_BUDGET_BUDGETMANAGER_HPP
#define HOME_BUDGET_BUDGETMANAGER_HPP

#pragma once

#include <string>
#include <utility>
#include <vector>
#include "domain/Money.hpp"
#include "domain/Transaction.hpp"


// na ten moment proste liczenie salda, zbieranie transakcji

class BudgetManager
{
private:
    std::vector<Transaction> transactions_;
    std::vector<std::string> categories_;
    int nextId_ = 1;

public:
    BudgetManager();
    // po podesłaniu szkieletu AI sugeruje stworzenie konstruktora przeniesienia - rzeczywiście Manager powinien startować od 0 a nie z wartościami
    explicit BudgetManager(std::vector<Transaction> transactions, std::vector<std::string> categories);

    void addCategory(const std::string& category);
    const std::vector<std::string>& getCategories() const;

    void addTransaction(Money amount,
                            TransactionType type,
                            const std::string& category,
                            const std::string& date,
                            const std::string& description);

    bool removeTransaction(int id);
    const std::vector<Transaction>& getTransactions() const;
    Money getBalance() const;


};


#endif //HOME_BUDGET_BUDGETMANAGER_HPP
