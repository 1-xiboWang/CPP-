#include "calculator.hpp"
#include <gtest/gtest.h>

TEST(CalculatorTest, Precedence) {
    Calculator c;
    EXPECT_DOUBLE_EQ(c.calculate("2+3*4"),14);
    EXPECT_DOUBLE_EQ(c.calculate("12/2/3"),2);
}
TEST(CalculatorTest, ParenthesesAndUnary) {
    Calculator c;
    EXPECT_DOUBLE_EQ(c.calculate("-(1+.5)*4"),-6);
}
TEST(CalculatorTest, NoHistoryOnError) {
    Calculator c;
    EXPECT_THROW(c.calculate("1/(3-3)"),std::invalid_argument);
    EXPECT_TRUE(c.history().empty());
}
TEST(CalculatorTest, SyntaxError) {
    Calculator c;
    EXPECT_THROW(c.calculate("(1+2"),std::invalid_argument);
    EXPECT_THROW(c.calculate("1.5.2"),std::invalid_argument);
}
TEST(CalculatorTest, Memory) {
    Calculator c;
    c.calculate("5-2");
    EXPECT_DOUBLE_EQ(c.calculate("ans*2"),6);
    EXPECT_EQ(c.history().size(),2U);
    c.clear();
    EXPECT_DOUBLE_EQ(c.calculate("ans"),0);
}
