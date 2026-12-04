//
// Created by szymc on 04.12.2026.
//

#include "../../include/domain/BudgetManager.hpp"
#include <algorithm>
#include <unordered_set>
#include "exceptions/BudgetExceptions.hpp"

BudgetManager::BudgetManager()
    : categories_{"Jedzenie", "Transport", "Rachunki", "Rozrywka", "Wynagrodzenie", "Inne"} {}


// będzie przechowywał dostepne, zapisane kategorie jako set

BudgetManager::BudgetManager(std::vector<Transaction> transactions,
                             std::vector<std::string> categories)
    : transactions_(std::move(transactions)),
      categories_(std::move(categories))
{
    // tutaj dodac weryfikacje czy kategorie sie nie duplikuja i czy id sa ok.
    // do przemyślenia.
}