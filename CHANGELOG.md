# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Niewydane]



> **_Basic setup (branch złączono dnia 04.12.2026):_**  
> ### Dodane
>- Pierwsze pliki konfiguracyjne (CMakeLists)
>- Układ projektu, foldery i pliki bazowe
>- Uzupełniono README.md o pełną, wymaganą, dokumentacje wraz z podziałem na poszczególne częsci w docs/.
>- Pierwszy test sprawdzający poprawność działania testowania i ogólnie całego buildu.
>- Wsparcie kodowanie UTF-8 dla kompilatorów MSVC i GCC.

> **_Road to v.0.1.0 (podstawowe transakcje i ich śledzenie)_**:
> ### Dodane
> - Utworzono pliki do klas potrzebnych w release v0.1.0:
>  - `BudgetExceptions.hpp`, obsługa błędów
>  - `BudgetManager.cpp` i `BudgetManager.hpp`, pewnego rodzaju interfejs, obsługuje i zapisuje transakcje i ich kategorie (zbudowany na ten moment z klasy Transaction)
>  - `Transaction.cpp` i `Transaction.hpp`, obsługa nowych transakcji, przypisanie typu, ID, daty, kategorii i opisu.
>  - `Money.hpp`, obsługa ogólnie numeryczna, przekonwertowuje wartości na grosze aby ograniczyć błędy zaokrągleń.
> ### Zmienione
> - `CMakeLists.txt`: dodano biblioteke statyczną `budget_core` dla plików w folderze `domain/`. 
> - Aktualizacja `docs/` i `README.md`.


## [0.1.0] - TBA


Utworzono pliki do klas potrzebnych w release v0.1.0:
- BudgetExceptions.hpp, obsługa błędów
- BudgetManager.cpp i BudgetManager.hpp, pewnego rodzaju interfejs, obsługuje i zapisuje transakcje i ich kategorie (zbudowany na ten moment z klasy Transaction)
- Transaction.cpp i Transaction.hpp, obsługa nowych transakcji, przypisanie typu, ID, daty, kategorii i opisu.
- Money.hpp, obsługa ogólnie numeryczna, przekonwertowuje wartości na grosze aby ograniczyć błędy zaokrągleń.

Jest to wstępna wersja, wymaga dopisania logiki BudgetManager.cpp, testów i obsługi wszystkie w main.cpp. Jest to podejście do przygotowania programu do wydania w wersji v0.1.0 - podstawowe transakcje i ich śledzenie.