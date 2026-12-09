#include <iostream>
#include "exceptions/BudgetExceptions.hpp" // obsługujemy błędy adekwatnie try/catchem
#include <limits>                           // const ValidationException& e w catchu, e.what()
#include <string>
#include "domain/BudgetManager.hpp"
#include "domain/Money.hpp"
#include "domain/Transaction.hpp"

// LLM: zaproponowanie układu main.cpp i wypisanie potrzebnych funkcji - realizacja kodu własna
// LLM: poprawki w realizacji kodu

namespace { // dobra praktyka, nie chce aby podczas linkowania doszlo do potencjalnych konfliktow
// HELPERY
    void clearInputBuffer() { // funkcja pomocnik do czyszczenia
        std::cin.clear(); // usuwanie oflagowania bledu - propozycja LLM
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        // usuwanie znakow z bufora, az do \n
    }

    int readInt(const std::string& prompt) {
        int value = 0;
        while (true) {
            std::cout << prompt; // wyswietlanie polecenie
            if (std::cin >> value) { // odczyt liczby (o ile to liczba)
                clearInputBuffer();
                return value; // podaje do programu
            }
            std::cout << "[Blad] Podaj poprawna liczbe calkowita.\n";
            clearInputBuffer(); // po bledzie usuwanie buforu
        }
    }

    double readDouble(const std::string& prompt) {
        double value = 0.0;
        while (true) {
            std::cout << prompt;
            if (std::cin >> value) {
                clearInputBuffer();
                return value;
            }
            std::cout << "[Blad] Podaj poprawna kwote (np. 49.99).\n";
            clearInputBuffer();
        }
    }

    std::string readLine(const std::string& prompt) {
        std::cout << prompt;
        std::string line;
        std::getline(std::cin, line);
        return line;
    }

    void printMenu() {
        std::cout << "\n=== BUDZET DOMOWY (v0.1.0) ===\n"
                  << "1. Dodaj transakcje\n"
                  << "2. Wyswietl wszystkie transakcje\n"
                  << "3. Usun transakcje po ID\n"
                  << "4. Pokaz aktualne saldo\n"
                  << "5. Dodaj nowa kategorie\n"
                  << "0. Wyjdz\n";
    }
// GŁÓWNE HANDLERY
    void handleAddTransaction(BudgetManager& manager) {
        int typeChoice = readInt("Typ (1 - Przychod, 2 - Wydatek): ");
        if (typeChoice != 1 && typeChoice != 2) {
            std::cout << "[Blad] Wybierz 1 lub 2.\n";
            return;
        }
        TransactionType type = (typeChoice == 1) ? TransactionType::Income : TransactionType::Expense;

        const auto& categories = manager.getCategories();
        std::cout << "Dostepne kategorie:\n";
        for (size_t i = 0; i < categories.size(); ++i) {
            std::cout << "  " << (i + 1) << ". " << categories[i] << "\n";
        }

        int catIndex = readInt("Wybierz numer kategorii: ");
        if (catIndex < 1 || static_cast<size_t>(catIndex) > categories.size()) {
            std::cout << "[Blad] Nieprawidlowy numer kategorii.\n";
            return;
        }
        const std::string& selectedCategory = categories[static_cast<size_t>(catIndex - 1)];

        double rawAmount = readDouble("Kwota (PLN): ");
        std::string date = readLine("Data (RRRR-MM-DD): ");
        std::string description = readLine("Opis: ");

        manager.addTransaction(Money::fromZloty(rawAmount), type, selectedCategory, date, description);
        std::cout << "-> Dodano transakcje.\n";
    }

    void handleListTransactions(const BudgetManager& manager) {
        const auto& transactions = manager.getTransactions();
        if (transactions.empty()) {
            std::cout << "Brak zapisanych transakcji.\n";
            return;
        }

        // LLM: pomoc w upiekszeniu outputu transakcji
        std::cout << "\n--- Lista transakcji ---\n";
        for (const auto& tx : transactions) {
            std::string sign = (tx.getType() == TransactionType::Income) ? "+" : "-";
            std::cout << "[" << tx.getId() << "] "
                      << tx.getDate() << " | "
                      << sign << tx.getAmount().toString() << " PLN | "
                      << tx.getCategory() << " | "
                      << tx.getDescription() << "\n";
        }
    }

    void handleRemoveTransaction(BudgetManager& manager) {
        int id = readInt("Podaj ID transakcji do usuniecia: ");
        if (manager.removeTransaction(id)) { // dostaje 0 lub liczbe usunietych transakcji
            std::cout << "-> Usunieto transakcje o ID " << id << ".\n";
        } else {
            std::cout << "-> Nie znaleziono transakcji o ID " << id << ".\n";
        }
    }

    void handleAddCategory(BudgetManager& manager) {
        std::string name = readLine("Nazwa nowej kategorii: ");
        manager.addCategory(name);
        std::cout << "-> Dodano kategorie '" << name << "'.\n";
        // blad powtorzenia/pustej kategorii wylapuje ValidationError
    }

} // namespace

int main() {
    BudgetManager manager;
    bool running = true;

    while (running) {
        printMenu();
        int choice = readInt("Wybor: ");

        try {
            switch (choice) {
                case 1:
                    handleAddTransaction(manager);
                    break;
                case 2:
                    handleListTransactions(manager);
                    break;
                case 3:
                    handleRemoveTransaction(manager);
                    break;
                case 4:
                    std::cout << "Aktualne saldo: " << manager.getBalance().toString() << " PLN\n";
                    break;
                case 5:
                    handleAddCategory(manager);
                    break;
                case 0:
                    running = false;
                    break;
                default:
                    std::cout << "[Blad] Nieznana opcja menu.\n";
                    break;
            }
        } catch (const ValidationException& e) {
            std::cerr << "[Blad walidacji] " << e.what() << "\n";
        } catch (const BudgetException& e) {
            std::cerr << "[Blad aplikacji] " << e.what() << "\n";
        }
    }

    std::cout << "Zamykanie programu.\n";
    return 0;
}