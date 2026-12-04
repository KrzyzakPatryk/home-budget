

#include "../../include/domain/Transaction.hpp"
#include "exceptions/BudgetExceptions.hpp" // tutaj wywalamy błąd i dajemy opis w błędzie
#include "domain/Money.hpp"

Transaction::Transaction(
    int id,
    Money amount,
    TransactionType type,
    const std::string& category,
    const std::string& date,
    const std::string& description
    )
    : id_(id),
    amount_(amount),
    type_(type),
    category_(category),
    date_(date),
    description_(description)
{
    if (id <= 0)
    {
        throw ValidationException("ID transakcji musi być dodatnie.");
    }
    if (amount <= Money())
    {
        throw ValidationException("Kwota transakcji musi być większa 0.");
    }
    if (category.empty())
    {
        throw ValidationException("Kategoria nie może być pusa.");
    }
    // Prosta walidacja formatu RRRR-MM-DD (10 znaków i myślniki na 4. oraz 7. pozycji) <- AI
    // nie korzystam z ctime bo dla mnie to zbyt dużo kombinowania, wole prostą metodę
    if (date.size() != 10 || date[4] != '-' || date[7] != '-')
    {
        throw ValidationException("Niepoprawny format daty, musi być RRRR-MM-DD.");
    }
}

int Transaction::getId() const
{
    return id_;
};

Money Transaction::getAmount() const // bez referencji aby przypadkiem nie zmienic kwoty
{
    return amount_; // przekazuje kopie obiektu Money, dalsze interfejsy decyduja o formatowaniu.
};

TransactionType Transaction::getType() const
{
    return type_;
};

const std::string& Transaction::getCategory() const
{
    return category_;
};

const std::string& Transaction::getDate() const
{
    return date_;
}

const std::string& Transaction::getDescription() const
{
    return description_;
};