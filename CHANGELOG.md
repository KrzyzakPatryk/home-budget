# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Niewydane]







## [0.1.0] - 09.12.2026

> **_Basic setup (branch złączono dnia 04.12.2026):_**  
> ### Dodane
>- Pierwsze pliki konfiguracyjne (CMakeLists)
>- Układ projektu, foldery i pliki bazowe
>- Uzupełniono README.md o pełną, wymaganą, dokumentacje wraz z podziałem na poszczególne częsci w docs/.
>- Pierwszy test sprawdzający poprawność działania testowania i ogólnie całego buildu.
>- Wsparcie kodowanie UTF-8 dla kompilatorów MSVC i GCC.

> **_Road to v0.1.0 (branch złączono dnia 09.12.2026):__**
> ### Dodane
> - Utworzono pliki do klas potrzebnych w release v0.1.0:
>  - `BudgetExceptions.hpp`, obsługa błędów
>  - `BudgetManager.cpp` i `BudgetManager.hpp`, pewnego rodzaju interfejs, obsługuje i zapisuje transakcje i ich kategorie (zbudowany na ten moment z klasy Transaction)
>  - `Transaction.cpp` i `Transaction.hpp`, obsługa nowych transakcji, przypisanie typu, ID, daty, kategorii i opisu.
>  - `Money.hpp`, obsługa ogólnie numeryczna, przekonwertowuje wartości na grosze aby ograniczyć błędy zaokrągleń.
>  - Rozpisano testy weryfikujące (mam nadzieję) wszystkie lub większość metod i klas `tests/`. Wszystko na zielono.
>  - Wstępny interfejs w `main.cpp` do obsługi wersji v0.1.0.
> ### Zmienione
> - `CMakeLists.txt`: dodano biblioteke statyczną `budget_core` dla plików w folderze `domain/`. 
> - Aktualizacja `docs/` i `README.md`.
> - Nowe testy weryfikujące poprawność działania sprawdzenia daty `tests_transcation.cpp`
> ### Naprawiono
> - Poprawiono walidację daty o nowe przypadki, lepsza weryfikacja (czy miesiac <=12, przestepne, dni zgadzaja sie z miesiacem)