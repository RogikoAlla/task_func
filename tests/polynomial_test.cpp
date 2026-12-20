#include "func/factory.hpp"

#include <gtest/gtest.h>

#include <vector>

// Полином из примера: значение, производная и строка.
TEST(Polynomial, ValueDerivativeAndString) {
  const func::TFunctionFactory factory;
  const func::TFunctionPtr g =
      factory.Create("polynomial", std::vector<double>{7, 0, 3, 15});
  EXPECT_DOUBLE_EQ((*g)(10.0), 15307.0);
  EXPECT_DOUBLE_EQ((*g)(2.0), 139.0);
  EXPECT_DOUBLE_EQ(g->GetDeriv(1.0), 51.0);
  EXPECT_DOUBLE_EQ(g->GetDeriv(10.0), 4560.0);
  EXPECT_EQ(g->ToString(), "7 + 0*x + 3*x^2 + 15*x^3");
  EXPECT_EQ(g->Type(), "polynomial");
}

// Полином из одного коэффициента — константа с нулевой производной.
TEST(Polynomial, ConstantPolynomialHasZeroDerivative) {
  const func::TFunctionFactory factory;
  const func::TFunctionPtr g =
      factory.Create("polynomial", std::vector<double>{7});
  EXPECT_DOUBLE_EQ((*g)(4.0), 7.0);
  EXPECT_DOUBLE_EQ(g->GetDeriv(4.0), 0.0);
  EXPECT_EQ(g->ToString(), "7");
}

// Отрицательный коэффициент печатается со знаком минус.
TEST(Polynomial, NegativeCoefficient) {
  const func::TFunctionFactory factory;
  const func::TFunctionPtr g =
      factory.Create("polynomial", std::vector<double>{1, -2});
  EXPECT_DOUBLE_EQ((*g)(3.0), -5.0);
  EXPECT_DOUBLE_EQ(g->GetDeriv(3.0), -2.0);
  EXPECT_EQ(g->ToString(), "1 + -2*x");
}

// Пустой список, число или отсутствие параметра дают исключение.
TEST(Polynomial, RejectsEmptyOrWrongParameter) {
  const func::TFunctionFactory factory;
  EXPECT_THROW(factory.Create("polynomial", std::vector<double>{}),
               std::logic_error);
  EXPECT_THROW(factory.Create("polynomial", 2.0), std::logic_error);
  EXPECT_THROW(factory.Create("polynomial"), std::logic_error);
}
