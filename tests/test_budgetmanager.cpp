#include <gtest/gtest.h>
#include "domain/BudgetManager.hpp"
#include "domain/Money.hpp"
#include "domain/Transaction.hpp"
#include "exceptions/BudgetExceptions.hpp"

// LLM: Pomysly na testy i poprawki kodu/logiki

// stan początkowy po utworzeniu
TEST(BudgetManagerTest, StartsEmptyWithDefaultCategories)
{
    BudgetManager manager;

    EXPECT_TRUE(manager.getTransactions().empty());
    EXPECT_EQ(manager.getBalance(), Money::fromGrosze(0));
    EXPECT_FALSE(manager.getCategories().empty());
}

// zarzadzanie kategoriami
TEST(BudgetManagerTest, AddsNewCategoryAndRejectsInvalidOnes)
{
    BudgetManager manager;
    const size_t initialCount = manager.getCategories().size();

    manager.addCategory("Sport");
    EXPECT_EQ(manager.getCategories().size(), initialCount + 1);
    EXPECT_EQ(manager.getCategories().back(), "Sport");

    // pusta nazwa kategorii test execptions
    EXPECT_THROW(manager.addCategory(""), ValidationException);

    // duplikaty kategorii test exceptions
    EXPECT_THROW(manager.addCategory("Sport"), ValidationException);
    EXPECT_THROW(manager.addCategory("Jedzenie"), ValidationException);
}

// dodawanie transakcji, automatyczne ID i liczenie salda
TEST(BudgetManagerTest, AddsTransactionsAssignsIdsAndCalculatesBalance)
{
    BudgetManager manager;

    manager.addTransaction(Money::fromZloty(5000.00), TransactionType::Income, "Wynagrodzenie", "2026-12-01", "Pensja");
    manager.addTransaction(Money::fromZloty(120.50), TransactionType::Expense, "Jedzenie", "2026-12-02", "Zakupy spozywcze");
    manager.addTransaction(Money::fromZloty(79.50), TransactionType::Expense, "Transport", "2026-12-03", "Bilet miesieczny");

    const auto& txs = manager.getTransactions();
    ASSERT_EQ(txs.size(), 3);
    EXPECT_EQ(txs[0].getId(), 1);
    EXPECT_EQ(txs[1].getId(), 2);
    EXPECT_EQ(txs[2].getId(), 3);

    // 5000.00 - 120.50 - 79.50 = 4800.00
    EXPECT_EQ(manager.getBalance(), Money::fromZloty(4800.00));
}

// błędne dane przy dodawaniu transakcji
TEST(BudgetManagerTest, RejectsInvalidTransactionWithoutBreakingIdSequence)
{
    BudgetManager manager;

    // kategoria nie istnieje
    EXPECT_THROW(
        manager.addTransaction(Money::fromZloty(50.0), TransactionType::Expense, "NieznanaKategoria", "2026-12-04", "Test"),
        ValidationException
    );

    // ujemna kwota (walidacja delegowana do klasy Transaction)
    EXPECT_THROW(
        manager.addTransaction(Money::fromZloty(-10.0), TransactionType::Expense, "Jedzenie", "2026-12-04", "Test"),
        ValidationException
    );

    // tu powinno być ID = 1, sprawdzam czy nie ma baboli i nie zlicza nawet gdy nie dodam trans.
    manager.addTransaction(Money::fromZloty(25.0), TransactionType::Expense, "Jedzenie", "2026-12-04", "Poprawny wpis");
    ASSERT_EQ(manager.getTransactions().size(), 1);
    EXPECT_EQ(manager.getTransactions()[0].getId(), 1);
}

// usuwanie transakcji
TEST(BudgetManagerTest, RemovesTransactionAndUpdatesBalance)
{
    BudgetManager manager;
    manager.addTransaction(Money::fromZloty(1000.0), TransactionType::Income, "Wynagrodzenie", "2026-12-01", "Przychod");
    manager.addTransaction(Money::fromZloty(200.0), TransactionType::Expense, "Rachunki", "2026-12-02", "Prad");

    // te id nie istnieje, powinno zwrocic false
    EXPECT_FALSE(manager.removeTransaction(999));
    EXPECT_EQ(manager.getTransactions().size(), 2); // czy na pewno nic nie usunelo

    // usuwam trans. o id = 2, zwraca true i przywraca saldo 1000
    EXPECT_TRUE(manager.removeTransaction(2));
    ASSERT_EQ(manager.getTransactions().size(), 1);
    EXPECT_EQ(manager.getBalance(), Money::fromZloty(1000.0));
}

// ladowanie gotowych danych i ustawianie nextId
TEST(BudgetManagerTest, ConstructorValidatesDataAndSetsNextId)
{
    std::vector<std::string> categories = {"Jedzenie", "Inne"};
    std::vector<Transaction> initialTxs = {
        Transaction(10, Money::fromZloty(100.0), TransactionType::Income, "Inne", "2026-12-01", "Start"),
        Transaction(25, Money::fromZloty(30.0), TransactionType::Expense, "Jedzenie", "2026-12-02", "Obiad")
    };

    BudgetManager manager(initialTxs, categories);
    EXPECT_EQ(manager.getBalance(), Money::fromZloty(70.0));

    // najwyzsze id to 25 wiec kolejny wydatek ma miec id = 26
    manager.addTransaction(Money::fromZloty(10.0), TransactionType::Expense, "Jedzenie", "2026-12-03", "Kawa");
    EXPECT_EQ(manager.getTransactions().back().getId(), 26);
}

// edge case dla konstruktora z pre-definiowanymi danymi
TEST(BudgetManagerTest, ConstructorThrowsOnInconsistentData)
{
    Transaction tx1(1, Money::fromZloty(50.0), TransactionType::Expense, "Jedzenie", "2026-12-01", "A");
    Transaction txDuplicateId(1, Money::fromZloty(20.0), TransactionType::Expense, "Jedzenie", "2026-12-02", "B");
    Transaction txUnknownCat(2, Money::fromZloty(20.0), TransactionType::Expense, "Brak", "2026-12-02", "C");

    // pusta kategoria
    EXPECT_THROW((BudgetManager({}, {"Jedzenie", ""})), ValidationException);

    // zduplikowana kategoria
    EXPECT_THROW((BudgetManager({}, {"Jedzenie", "Jedzenie"})), ValidationException);

    // zduplikowane id transakcji
    EXPECT_THROW((BudgetManager({tx1, txDuplicateId}, {"Jedzenie"})), ValidationException);

    // transakcja korzysta z kategorii, której nie ma w przekazanym wektorze
    EXPECT_THROW((BudgetManager({txUnknownCat}, {"Jedzenie"})), ValidationException);
}