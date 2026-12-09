# LLM: Gemini pomogło z doborem wersji C++ i wyjaśniło jak konfiguruje się CMakeLists,
# wykonanie pliku samodzielne z weryfikacją przez LLM.
# W C++20 pojawiają się funkcje ułatwiające pisania tego programu.
cmake_minimum_required(VERSION 3.14)
project(home-budget VERSION 0.0.1 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)


# OBSŁUGA KODOWANIA UTF-8 <- GEMINI
if(MSVC) # dla VS
    add_compile_options(/utf-8)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang") # dla GCC!
    add_compile_options(-finput-charset=UTF-8 -fexec-charset=UTF-8)
endif()

# POPRAWNE LINKOWANIE IMPLEMENTACJA -> HEADER
add_library(budget_core STATIC src/domain/BudgetManager.cpp src/domain/Transaction.cpp) # poźniej dodać jak będę miał .cpp'ki z klasami, static tu bedzie
target_include_directories(budget_core PUBLIC include) # headery do posklejania z implementacjami, tu musi być potem PUBLIC aby linkujace obiekty wiedzialy skad brac header files
# budget_core - ładuje tam surowy kod z src/ do biblioteki (STATIC)

# daje info korzystajacym z tego targetu gdzie są header files (INTERFACE)
# zarowno target i linkowany obiekt wiedza gdzie sa header files (PUBLIC)
# target przy kompilacji swoich .cpp wie gdzie są header files ale już podlinkowane obiekty nie dostaną tego info (PRIVATE)

# GŁÓWNA APKA
add_executable(budget_app src/main.cpp)
target_link_libraries(budget_app PRIVATE budget_core)

# TESTY (generowane przez LLM w połączeniu z poradnikami na internecie)
include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.18.0.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# INIT TESTOW
enable_testing()
add_executable(budget_tests tests/test_sanity.cpp tests/test_transaction.cpp
        tests/test_money.cpp
        tests/test_budgetmanager.cpp)
target_link_libraries(budget_tests PRIVATE budget_core GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(budget_tests)

