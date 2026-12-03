# LLM: Gemini pomogło z doborem wersji C++ i wyjaśniło jak konfiguruje się CMakeLists,
# wykonanie pliku samodzielne z weryfikacją przez LLM.
# W C++20 pojawiają się funkcje ułatwiające pisania tego programu.
cmake_minimum_required(VERSION 3.14)
project(home-budget VERSION 0.0.1 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# POPRAWNE LINKOWANIE IMPLEMENTACJA -> HEADER
add_library(budget_core INTERFACE) # poźniej dodać jak będę miał .cpp'ki z klasami
target_include_directories(budget_core INTERFACE include) # headery do posklejania z implementacjami

# GŁÓWNA APKA
add_executable(budget_app main.cpp)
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
add_executable(budget_tests tests/test_sanity.cpp)
target_link_libraries(budget_tests PRIVATE budget_core GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(budget_tests)