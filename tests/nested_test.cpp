#include "func/factory.hpp"
#include "func/operators.hpp"

#include <gtest/gtest.h>

#include <vector>

// Вложенное (f + g) * x: значение и производная.
TEST(Nested, MultipliesSumByAnotherFunction) {
  const func::TFunctionFactory factory;
  const auto f = factory.Create("power", 2);
  const auto g = factory.Create("polynomial", std::vector<double>{7, 0, 3, 15});
  const auto h = factory.Create("ident");
  const func::TFunction expr = (*f + *g) * *h;
  EXPECT_DOUBLE_EQ(expr(1.0), 26.0);
  EXPECT_DOUBLE_EQ(expr(2.0), 286.0);
  EXPECT_DOUBLE_EQ(expr.GetDeriv(1.0), 79.0);
  EXPECT_DOUBLE_EQ(expr.GetDeriv(2.0), 535.0);
}

// (x - 1) / 2 имеет производную 0.5.
TEST(Nested, DividesDifferenceByConstant) {
  const func::TFunctionFactory factory;
  const auto x = factory.Create("ident");
  const auto one = factory.Create("const", 1.0);
  const auto two = factory.Create("const", 2.0);
  const func::TFunction expr = (*x - *one) / *two;
  EXPECT_DOUBLE_EQ(expr(1.0), 0.0);
  EXPECT_DOUBLE_EQ(expr(5.0), 2.0);
  EXPECT_DOUBLE_EQ(expr.GetDeriv(1.0), 0.5);
  EXPECT_DOUBLE_EQ(expr.GetDeriv(5.0), 0.5);
}

// (x + 1)(x + 2) в точке 3: значение 20, производная 9.
TEST(Nested, DifferentiatesProductOfSums) {
  const func::TFunctionFactory factory;
  const auto x = factory.Create("ident");
  const auto one = factory.Create("const", 1.0);
  const auto two = factory.Create("const", 2.0);
  const func::TFunction expr = (*x + *one) * (*x + *two);
  EXPECT_DOUBLE_EQ(expr(3.0), 20.0);
  EXPECT_DOUBLE_EQ(expr.GetDeriv(3.0), 9.0);
}
