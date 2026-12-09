#include <gtest/gtest.h>
#include "domain/Money.hpp"
#include "exceptions/BudgetExceptions.hpp"

TEST(MoneyTest, ShouldCreateValidObject)
{
    Money money = Money::fromGrosze(1040);
    EXPECT_EQ(money.toGrosze(), 1040);
    EXPECT_EQ(money.toZloty(), 10.4);
    EXPECT_EQ(money.toString(), "10.40");

    Money money2 = Money::fromZloty(10.99);
    EXPECT_EQ(money2.toZloty(), 10.99);
    EXPECT_EQ(money2.toString(), "10.99");
    EXPECT_EQ(money2.toGrosze(), 1099);

    Money money3 = Money::fromZloty(-30);
    EXPECT_EQ(money3.toGrosze(), -3000);
    EXPECT_EQ(money3.toZloty(), -30);
    EXPECT_EQ(money3.toString(), "-30.00");

    Money money4;
    EXPECT_EQ(money4.toZloty(), 0);
    EXPECT_EQ(money4.toString(), "0.00");


}

TEST(MoneyTest, OperatorsCheck)
{
    Money money = Money::fromGrosze(1040);
    Money money2 = Money::fromZloty(10.99);

    Money money_sum = money+money2;
    EXPECT_EQ(money_sum.toZloty(), 21.39);
    EXPECT_EQ(money_sum.toString(), "21.39");
    EXPECT_EQ(money_sum.toGrosze(), 2139);

    Money money_subs = money-money2;
    EXPECT_EQ(money_subs.toZloty(), -0.59);
    EXPECT_EQ(money_subs.toString(), "-0.59");
    EXPECT_EQ(money_subs.toGrosze(), -59);

    Money money_neg = -money_subs;
    EXPECT_EQ(money_neg.toZloty(), 0.59);
    EXPECT_EQ(money_neg.toString(), "0.59");
    EXPECT_EQ(money_neg.toGrosze(), 59);

    EXPECT_EQ(money_neg>money_subs, true);
}