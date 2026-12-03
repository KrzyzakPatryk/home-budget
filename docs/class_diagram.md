## Architektura i diagram klas
Projekt oddziela warstwę domenową (`include/domain`, `include/io`, `include/reports`) od warstwy interfejsu użytkownika (`src/main.cpp`), co umożliwia niezależne testowanie logiki biznesowej.

```mermaid
classDiagram
    class BudgetManager {
        -vector~Transaction~ transactions
        -map~string, CategoryLimit~ limits
        +addTransaction(Transaction)
        +removeTransaction(int id)
        +setCategoryLimit(string, double)
        +importTransactions(ITransactionImporter, string)
        +generateMonthlyReport(int year, int month) MonthlyReport
    }

    class Transaction {
        -int id
        -double amount
        -TransactionType type
        -string category
        -string date
        -string description
        +getAmount() double
        +getCategory() string
        +getDate() string
    }

    class CategoryLimit {
        -string category
        -double limitAmount
        +checkStatus(double currentSpent) LimitStatus
    }

    class ITransactionImporter {
        <<interface>>
        +import(string filePath)* vector~Transaction~
    }

    class StandardCsvImporter {
        +import(string filePath) vector~Transaction~
    }

    class BankCsvImporter {
        +import(string filePath) vector~Transaction~
    }

    class BudgetException {
        <<exception>>
    }

    class ValidationException
    class FileFormatException

    BudgetManager *-- Transaction : składa się z
    BudgetManager *-- CategoryLimit : przechowuje
    BudgetManager ..> ITransactionImporter : używa
    ITransactionImporter <|.. StandardCsvImporter : implementuje
    ITransactionImporter <|.. BankCsvImporter : implementuje
    BudgetException <|-- ValidationException
    BudgetException <|-- FileFormatException
```