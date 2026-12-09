

#include "../../include/domain/Transaction.hpp"
#include <charconv>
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
        throw ValidationException("ID transakcji musi byc dodatnie.");
    }
    if (amount <= Money())
    {
        throw ValidationException("Kwota transakcji musi byc wieksza 0.");
    }
    if (category.empty())
    {
        throw ValidationException("Kategoria nie może być pusta.");
    }

    // WALIDACJA DATY

    // Prosta walidacja formatu RRRR-MM-DD (10 znaków i myślniki na 4. oraz 7. pozycji) <- AI
    // nie korzystam z ctime bo dla mnie to zbyt dużo kombinowania, wole prostą metodę
    if (date.size() != 10 || date[4] != '-' || date[7] != '-')
    {
        throw ValidationException("Niepoprawny format daty, musi byc RRRR-MM-DD.");
    }

    int year = 0;
    int month = 0;
    int day = 0;

    // LLM: zaproponowalo uzycie from_chars, spoko funkcja bo nie rzuca wyjatkami
    // latwa weryfikacja czy nie natrafie na char po drodze
    auto [p1, ec1] = std::from_chars(date.data(), date.data() + 4, year);
    auto [p2, ec2] = std::from_chars(date.data() + 5, date.data() + 7, month);
    auto [p3, ec3] = std::from_chars(date.data() + 8, date.data() + 10, day);

    if (ec1 != std::errc{} || p1 != date.data() + 4 || // std::errc to brak bledu parsowania
        ec2 != std::errc{} || p2 != date.data() + 7 || // weryfikacja czy kazdy ze znakow to cyfra
        ec3 != std::errc{} || p3 != date.data() + 10) // jak nie to from_chars powinno zatrzymac
    {                                 // sie na problematycznym elemencie, jak OK to idzie do konca
        throw ValidationException("Data moze zawierac wylacznie cyfry i myslniki w formacie RRRR-MM-DD.");
    }

    if (year < 0 || month < 1 || month > 12)
    {
        throw ValidationException("Niepoprawny rok lub miesiac.");
    }

    int daysInMonth[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

    // LLM: poinformowalo o weryfikacji roku przestepnego i dalo mi ten kod
    bool leapYear = (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
    if (leapYear)
    {
        daysInMonth[1] = 29;
    }

    if (day < 1 || day > daysInMonth[month - 1])
    {
        throw ValidationException("Niepoprawny dzien.");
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