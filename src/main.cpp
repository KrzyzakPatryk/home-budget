#include <iostream>
#include "exceptions/BudgetExceptions.hpp" // obsługujemy błędy adekwatnie try/catchem
                                            // const ValidationException& e w catchu, e.what()

int main()
{
    std::cout << "Budżet domowy - wersja testowa, test poprawności struktury projektu" << std::endl;
    return 0;
}