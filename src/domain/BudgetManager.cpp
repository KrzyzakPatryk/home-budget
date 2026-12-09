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
    // bra k duplikatów, całościowo wykoanne przez LLM
    std::unordered_set<std::string> uniqueCategories;
    for (const auto& cat : categories_) {
        if (cat.empty()) {
            throw ValidationException("Nazwa kategorii nie moze byc pusta.");
        }
        if (!uniqueCategories.insert(cat).second) {
            throw ValidationException("Zduplikowana kategoria: " + cat);
        }
    }

    // unikalność ID transakcji, poprawność kategorii oraz najwyższe ID, całościowo LLM
    std::unordered_set<int> seenIds;
    int maxId = 0;

    for (const auto& tx : transactions_) {
        if (!seenIds.insert(tx.getId()).second) {
            throw ValidationException("Zduplikowane ID transakcji: " + std::to_string(tx.getId()));
        }
        if (!uniqueCategories.contains(tx.getCategory())) {
            throw ValidationException("Transakcja uzywa nieznanej kategorii: " + tx.getCategory());
        }
        if (tx.getId() > maxId) {
            maxId = tx.getId();
        }
    }
    nextId_ = maxId + 1;
}

// LLM jedynie sprawdził czy dobrze zaimplementowalem metody klasy.

void BudgetManager::addCategory(const std::string& category) {
    if (category.empty()) {
        throw ValidationException("Nazwa kategorii nie moze byc pusta.");
    }
    if (std::ranges::find(categories_, category) != categories_.end()) {
        throw ValidationException("Kategoria '" + category + "' juz istnieje.");
    }
    categories_.push_back(category);
}

const std::vector<std::string>& BudgetManager::getCategories() const {
    return categories_;
}

void BudgetManager::addTransaction(Money amount,
                                   TransactionType type,
                                   const std::string& category,
                                   const std::string& date,
                                   const std::string& description) {
    if (std::ranges::find(categories_, category) == categories_.end()) {
        throw ValidationException("Nieznana kategoria: '" + category + "'. Dodaj ja najpierw.");
    }
    Transaction tx(nextId_, amount, type, category, date, description);
    // trans. samo weryfikuje czy amount > 0 i czy data ok
    transactions_.push_back(std::move(tx));
    ++nextId_;
}

// LLM poprawił i zasugerował użycie erase_if zamiast mojej poprzedniej kombinatoryki
// człowiek niestety glupszy od ai :(
bool BudgetManager::removeTransaction(int id) {
    const auto removedCount = std::erase_if(transactions_, [id](const Transaction& tx) {
        return tx.getId() == id; // przekazujemy lambdzie id z removeTrans, przejmujemy do
        // zmiennej "tx" aktualnie sprawdzany element przez erase_if, zwracamy True i usuwamy
        // jezeli id sie pokrywaja, fajnie przemyslane ai.
    });
    return removedCount > 0;
}

const std::vector<Transaction>& BudgetManager::getTransactions() const {
    return transactions_;
}

Money BudgetManager::getBalance() const {
    Money balance;
    for (const auto& tx : transactions_) {
        if (tx.getType() == TransactionType::Income) {
            balance += tx.getAmount();
        } else {
            balance -= tx.getAmount();
        }
    }
    return balance;
}