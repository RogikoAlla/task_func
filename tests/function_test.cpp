#include "func/function.hpp"

#include <gtest/gtest.h>

TEST(TFunction, CallsValueFunctor) {
  func::TFunction plusOne([](double x) { return x + 1.0; },
                          [](double) { return 1.0; });
  EXPECT_DOUBLE_EQ(plusOne(10.0), 11.0);
  EXPECT_DOUBLE_EQ(plusOne(-2.0), -1.0);
}

TEST(TFunction, CallsDerivativeFunctor) {
  func::TFunction square([](double x) { return x * x; },
                         [](double x) { return 2.0 * x; });
  EXPECT_DOUBLE_EQ(square.GetDeriv(3.0), 6.0);
  EXPECT_DOUBLE_EQ(square.GetDeriv(0.0), 0.0);
}
