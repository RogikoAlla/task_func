#include "func/function.hpp"

#include <gtest/gtest.h>

// Собирает функцию x + 1 без фабрики.
func::TFunction MakeLinear() {
  return func::TFunction([](double x) { return x + 1.0; },
                         [](double) { return 1.0; },
                         [] { return std::string("x + 1"); }, "custom");
}

// Проверяет, что operator() вызывает функтор значения.
TEST(TFunction, CallsValueFunctor) {
  const func::TFunction plusOne = MakeLinear();
  EXPECT_DOUBLE_EQ(plusOne(10.0), 11.0);
  EXPECT_DOUBLE_EQ(plusOne(-2.0), -1.0);
}

// Проверяет, что GetDeriv вызывает функтор производной.
TEST(TFunction, CallsDerivativeFunctor) {
  func::TFunction square([](double x) { return x * x; },
                         [](double x) { return 2.0 * x; },
                         [] { return std::string("x^2"); }, "custom");
  EXPECT_DOUBLE_EQ(square.GetDeriv(3.0), 6.0);
  EXPECT_DOUBLE_EQ(square.GetDeriv(0.0), 0.0);
}

// Проверяет ToString и метку вида.
TEST(TFunction, ReturnsStoredStringAndType) {
  const func::TFunction plusOne = MakeLinear();
  EXPECT_EQ(plusOne.ToString(), "x + 1");
  EXPECT_EQ(plusOne.Type(), "custom");
}
