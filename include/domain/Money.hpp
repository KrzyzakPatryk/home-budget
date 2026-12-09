//
// Ogólnie sam pomysł mój a pomoc w rozpisaniu kodu, poprawki przez Gemini
//

#ifndef HOME_BUDGET_MONEY_HPP
#define HOME_BUDGET_MONEY_HPP

#pragma once // ktoś na stackoverflow powiedzial, ze stosuje i .h guardy i pragma wiec czemu nie

#include <cmath>
#include <compare>
#include <cstdlib>
#include <string>
#include "exceptions/BudgetExceptions.hpp"

class Money {
private:
    long long grosze_;

    explicit Money(long long grosze) : grosze_(grosze) {} // konstruktor prywatny wymusza na użytkowniku
                                                    // wybór sposobu skonstruowania obiektu (from*)

public:
    Money() : grosze_(0) {}

    static Money fromGrosze(long long grosze) {
        return Money(grosze);
    }

    static Money fromZloty(double zloty) {
        if (!std::isfinite(zloty)) { // walidacja > 0 realizowana w transakcji
            throw ValidationException("Kwota musi byc skonczona liczba.");
        }
        return Money(std::llround(zloty * 100.0)); // zwraca long long
    }

    long long toGrosze() const { return grosze_; }
    double toZloty() const { return static_cast<double>(grosze_) / 100.0; }

    std::string toString() const {
        long long absGrosze = std::abs(grosze_);
        long long zl = absGrosze / 100;
        long long gr = absGrosze % 100;

        std::string sign = (grosze_ < 0) ? "-" : "";
        std::string grStr = (gr < 10 ? "0" : "") + std::to_string(gr);
        return sign + std::to_string(zl) + "." + grStr;
    }

    // Operatory arytmetyczne | LLM: pomoc z operatorami i podkreslenie, ze wczesniej ich nie bylo
    // Dodatkowe zabezpieczenie przed mnożeniem np. id * Money itd., spoko opcja
    Money operator+(const Money& other) const { return Money(grosze_ + other.grosze_); }
    Money operator-(const Money& other) const { return Money(grosze_ - other.grosze_); }
    Money operator-() const { return Money(-grosze_); }

    Money& operator+=(const Money& other) {
        grosze_ += other.grosze_;
        return *this;
    }

    Money& operator-=(const Money& other) {
        grosze_ -= other.grosze_;
        return *this;
    }

    // C++20: automatycznie generuje ==, !=, <, <=, >, >=,
    auto operator<=>(const Money&) const = default;
};

#endif //HOME_BUDGET_MONEY_HPP
