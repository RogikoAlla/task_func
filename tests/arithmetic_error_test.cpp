#include "func/factory.hpp"
#include "func/operators.hpp"

#include <gtest/gtest.h>

#include <vector>

// Строка, голое число и указатель без разыменования дают исключение.
TEST(ArithmeticErrors, RejectsUnsupportedTypes) {
  const func::TFunctionFactory factory;
  const auto f = factory.Create("power", 2);
  const auto g =
      factory.Create("polynomial", std::vector<double>{7, 0, 3, 15});

  EXPECT_THROW(*f + "abc", std::logic_error);
  EXPECT_THROW(*f + 1.0, std::logic_error);
  EXPECT_THROW(1.0 + *f, std::logic_error);
  EXPECT_THROW(f + g, std::logic_error);
  EXPECT_THROW(*f - "abc", std::logic_error);
  EXPECT_THROW(*f * "abc", std::logic_error);
  EXPECT_THROW(*f / "abc", std::logic_error);

  EXPECT_DOUBLE_EQ((*f + *g)(1.0), 26.0);
  EXPECT_DOUBLE_EQ((*f + *g)(10.0), 15407.0);
}
