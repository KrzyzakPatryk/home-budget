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
}

