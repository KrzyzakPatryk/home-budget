#include <gtest/gtest.h>

// poprawne tworzenie obiektu, wyjatki, edge case (zla data, kwota, brak kategorii itd)

#include "domain/Transaction.hpp"
#include "domain/Money.hpp"
#include "exceptions/BudgetExceptions.hpp"

// LLM dokonało refaktoryzacji, dodało brakujacy test dla niepoprawnej kwoty i ID.
// Pomogło również z nazwami testów i sposobem ich pisania. Wszystko inne napisane ręcznie.
TEST(TransactionTest, ShouldCreateValidTransaction) {
    const Money amount = Money::fromZloty((150.50));
    Transaction tx(1, amount, TransactionType::Income, "Jedzenie", "2026-06-06", "Zakupy spożywcze");

    EXPECT_EQ(tx.getId(), 1);
    EXPECT_EQ(tx.getAmount(), amount);
    EXPECT_EQ(tx.getType(), TransactionType::Income);
    EXPECT_EQ(tx.getCategory(), "Jedzenie");
    EXPECT_EQ(tx.getDate(), "2026-06-06");
    EXPECT_EQ(tx.getDescription(), "Zakupy spożywcze");
}


TEST(TransactionTest, ShouldThrowWhenIdIsInvalid) {
    const Money amount = Money::fromZloty((150.50));

    EXPECT_THROW(Transaction(0, amount, TransactionType::Expense, "Inne", "2026-06-06", ""), ValidationException);
    EXPECT_THROW(Transaction(-5, amount, TransactionType::Expense, "Inne", "2026-06-06", ""), ValidationException);
}


TEST(TransactionTest, ShouldThrowWhenAmountIsInvalid) {
    const Money zeroAmount;

    EXPECT_THROW(Transaction(1, zeroAmount, TransactionType::Expense, "Inne", "2026-06-06", ""), ValidationException);
}


TEST(TransactionTest, ShouldThrowWhenCategoryIsEmpty) {
    const Money amount = Money::fromZloty(50);

    EXPECT_THROW(Transaction(1, amount, TransactionType::Expense, "", "2026-06-06", ""), ValidationException);
}


TEST(TransactionTest, ShouldThrowWhenDateFormatIsInvalid) {
    const Money amount = Money::fromZloty(50);


    EXPECT_THROW(Transaction(1, amount, TransactionType::Expense, "Inne", "20260606", ""), ValidationException); // brak myslnikw
    EXPECT_THROW(Transaction(1, amount, TransactionType::Expense, "Inne", "06-06-2026", ""), ValidationException); // zla kolejnosć/format
    EXPECT_THROW(Transaction(1, amount, TransactionType::Expense, "Inne", "2026/06/06", ""), ValidationException); // zle znaki
    EXPECT_THROW(Transaction(1, amount, TransactionType::Expense, "Inne", "2026-40-03",""), ValidationException); // miesiac > 12
    EXPECT_THROW(Transaction(1, amount, TransactionType::Expense, "Inne", "2026-01-32", ""), ValidationException); // styczen ma 31 dni
    EXPECT_THROW(Transaction(1, amount, TransactionType::Expense, "Inne", "2026-04-31", ""), ValidationException);
    // kwiecien ma 30 dni
}

// LLM: dopisanie testow pod swoj kod z weryfiakcji roku przestepnego
TEST(TransactionTest, ShouldValidateLeapYearsCorrectly) {
    const Money amount = Money::fromZloty(50);

    // Lata nieprzestepne -> 29 lutego musi rzucic wyjatek
    EXPECT_THROW(Transaction(1, amount, TransactionType::Expense, "Inne", "2026-02-29", ""), ValidationException);
    EXPECT_THROW(Transaction(1, amount, TransactionType::Expense, "Inne", "1900-02-29", ""), ValidationException); // podzielny przez 100, ale nie przez 400

    // Lata przestepne -> 29 lutego musi przejsc
    EXPECT_NO_THROW(Transaction(1, amount, TransactionType::Expense, "Inne", "2024-02-29", ""));
    EXPECT_NO_THROW(Transaction(1, amount, TransactionType::Expense, "Inne", "2000-02-29", "")); // podzielny przez 400
}

TEST(TransactionTest, ShouldAcceptValidBoundaryDates) {
    const Money amount = Money::fromZloty(50);

    EXPECT_NO_THROW(Transaction(1, amount, TransactionType::Expense, "Inne", "2026-01-01", ""));
    EXPECT_NO_THROW(Transaction(1, amount, TransactionType::Expense, "Inne", "2026-12-31", ""));
}