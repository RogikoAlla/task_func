#include "func/function.hpp"

#include <gtest/gtest.h>

TEST(TFunction, CallsValueFunctor) {
  func::TFunction plusOne([](double x) { return x + 1.0; });
  EXPECT_DOUBLE_EQ(plusOne(10.0), 11.0);
  EXPECT_DOUBLE_EQ(plusOne(-2.0), -1.0);
}
