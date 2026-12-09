# home-budget
Ewidencja przychodów i wydatków w kategoriach, import wyciągu z banku w CSV, raporty miesięczne i limity budżetowe z ostrzeżeniami.
Aplikacja sterowana z interfejsem realizowanym w konsoli,
Oddzielnie zrealizowana dokumentacja, dla lepszej czytelności, dostępna jest również w "docs/".

> Status: wydano wersje v0.1.0.

## Funkcje
* **Ewidencja transakcji:** dodawanie, przeglądanie i usuwanie przychodów oraz wydatków z przypisaniem do kategorii, daty (`RRRR-MM-DD`) i opisu.
* **Import z plików CSV:** obsługa różnych formatów plików wejściowych (własny standardowy format CSV oraz format eksportu bankowego).
* **Limity budżetowe i ostrzeżenia:** definiowanie miesięcznych limitów dla wybranych kategorii wraz z automatycznym ostrzeganiem po przekroczeniu progu 80% oraz 100% budżetu.
* **Raporty miesięczne:** generowanie bilansu przychodów, wydatków i salda dla wskazanego miesiąca i roku z podziałem na kategorie oraz eksport raportu do pliku tekstowego.
* **Trwałość danych:** automatyczny zapis i odczyt stanu budżetu z lokalnego pliku danyc

## Budowanie, uruchamianie i testy

### Wymagania i platforma docelowa
* **Platforma docelowa:** Windows 10/11 (x64).
* **Kompilator:** wspierający standard **C++20**. 
* **Narzędzie budowania:** CMake w wersji **3.14** lub nowszej.
* **Biblioteka testów:** GoogleTest v1.18.0 (pobierana automatycznie przez CMake `FetchContent` podczas konfiguracji projektu).

### Konfiguracja i budowanie projektu
```powershell
cmake -B build
cmake --build build --config Release
```

### Uruchomienie aplikacji
```powershell
.\build\Release\budget_app.exe
```
*(W przypadku kompilatora MinGW: `.\build\budget_app.exe`)*

### Uruchomienie testów jednostkowych (jedno polecenie)
```powershell
ctest --test-dir build -C Release --output-on-failure
```
Testy uruchamiają się też automatycznie w GitHub Actions przy każdym pushu do gałęzi `main`.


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
    ITransactionImporter <| .. StandardCsvImporter : implementuje
    ITransactionImporter <| .. BankCsvImporter : implementuje
    BudgetException <|-- ValidationException
    BudgetException <|-- FileFormatException
```

## Mapa koncepcji obiektowych

| Koncepcja          | Klasy i pliki                                                                                                                                                                      | Uzasadnienie zastosowania                                                                                                                                                                                                                 |
|:-------------------|:-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|:------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| **Hermetyzacja**   | `Transaction` (`include/domain/Transaction.hpp`, `src/domain/Transaction.cpp`), `BudgetManager` (`include/domain/BudgetManager.hpp`, `src/domain/BudgetManager.cpp`)               | Pola reprezentujące kwotę, datę, kategorię oraz kolekcję transakcji są prywatne. Modyfikacja stanu odbywa się wyłącznie przez metody publiczne, które wymuszają niezmienniki (np. kwota $> 0$, poprawny format daty, brak duplikatów ID). |
| **Abstrakcja**     | `ITransactionImporter` (`include/io/ITransactionImporter.hpp`)                                                                                                                     | Definiuje ogólny kontrakt wczytywania transakcji z pliku bez uzależniania logiki budżetu od konkretnego układu kolumn czy separatorów w pliku źródłowym.                                                                                  |
| **Dziedziczenie**  | `StandardCsvImporter`, `BankCsvImporter` dziedziczące po `ITransactionImporter` (`include/io/*.hpp`) oraz hierarchia `BudgetException` (`include/exceptions/BudgetExceptions.hpp`) | Pozwala wydzielić wspólną logikę walidacji i obsługi błędów pliku do klasy bazowej oraz wyspecjalizować parsery pod różne formaty wyciągów bankowych.                                                                                     |
| **Polimorfizm**    | `BudgetManager::importTransactions(const ITransactionImporter&, ...)` (`src/domain/BudgetManager.cpp`)                                                                             | Menedżer budżetu operuje na referencji do interfejsu bazowego `ITransactionImporter`. Dodanie obsługi nowego banku w przyszłości nie wymaga modyfikacji kodu klasy `BudgetManager`.                                                       |
| **Kompozycja**     | `BudgetManager` (`include/domain/BudgetManager.hpp`)                                                                                                                               | Klasa zarządza cyklem życia kolekcji obiektów `Transaction` oraz `CategoryLimit`, budując z nich spójny stan domowego budżetu.                                                                                                            |
| **Obsługa błędów** | `BudgetException`, `ValidationException`, `FileFormatException` (`include/exceptions/BudgetExceptions.hpp`)                                                                        | Warstwa domenowa sygnalizuje błędne dane wejściowe lub uszkodzone pliki CSV za pomocą dedykowanych wyjątków zamiast wypisywania komunikatów na konsolę, co ułatwia obsługę błędów w UI oraz weryfikację w testach jednostkowych.          |

## Rejestr użycia LLM

| Plik / fragment                                                                                 | Narzędzie | Do czego użyto i jak zweryfikowano                                                                                                                                                                                                                                                                                                                                                                                 |
|:------------------------------------------------------------------------------------------------|:----------|:-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| `README.md` (szkielet dokumentacji i diagram Mermaid)                                           | Gemini    | Wygenerowano początkową strukturę pliku `README.md` oraz diagram klas; zweryfikowano zgodność z wymaganiami przedmiotu i dostosowano nazwy klas oraz poleceń do faktycznego stanu repozytorium.                                                                                                                                                                                                                    |
| Ogólna kolejność realizacji projektu                                                            | Gemini    | Podpowiedzi co do kolejności realizacji projektu, roadmap.                                                                                                                                                                                                                                                                                                                                                         |
| Pomoc w realizacji `CMakeLists.txt`, `tests\test_sanity.cpp`, `ci.yml`                          | Gemini    | Weryfikacja poprawności rozpisania części odpowiedzialnej za pliki src i include. Rozpisanie i wyjaśnienie części testów programu. wyjasniło rodzaje testów i zasugerowało, które kiedy są używane. W pełni wygenerowane ci.yml, sprawdzone ręcznie. Poprawa przełączenia kodowania UFT-8, próbowałem dać funkcje dla MSVC a używam przecież GCC :c.... Dlatego gemini zaproponował wsparcie dla obu kompilatorów. |
| Pomoc w rozpisaniu logiki, weryfikacja poprawności i niektóre funkcje/implementacje w `domain/` | Gemini    | Propozycje rozwiąń, weryfikacja mojego kodu i proponowanie ulepszeń - część z zaproponowanych rozwiązań/implementacji przekopiowano. Wszystkie części AI są adekwatnie oznaczone w poszczególnych plikach.                                                                                                                                                                                                         |
| `BudgetManager.cpp`                                                                             | Gemini    | Wygenerował kod do konstruktora już uzupełnionego jakimiś danymi - walidacja danych przde wszystkim z metod dostępnych w C++20. Weryfikacja mojego kodu i pare poprawek, wszystko opisane szczegołowo w pliku.                                                                                                                                                                                                     |
| `test_budgetmanager.cpp`                                                                        | Gemini    | Pomysly na testy i poprawki kodu/logiki                                                                                                                                                                                                                                                                                                                                                                            |
| `main.cpp`                                                                                      | Gemini    | Zaproponowanie struktury kodu, funkcji jakie powinny się tam znaleźć i podpowiedzi/poprawki podczas własnoręcznej implementacji funkcji.                                                                                                                                                                                                                                                                           |
| `test_transaction.cpp` i `Transaction.cpp`                                                      | Gemini    | Opisane dokładniej w pliku, podpowiedź co do użycia funkcji podczas walidacji daty, kod i testy weryfikacji roku przestępnego. Reszta z nowej weryfikacji daty własna                                                                                                                                                                                                                                              |