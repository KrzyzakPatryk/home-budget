#include <gtest/gtest.h>

// Sprawdzam czy podstawowe narzędzia w ogóle działają, nie testuje kodu.
// LLM: wyjasniło rodzaje testów i zasugerowało, które kiedy są używane.
TEST(SanityCheck, BasicMathWorks) {
    EXPECT_EQ(2 + 2, 4);
}