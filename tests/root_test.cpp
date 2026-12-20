#include "func/factory.hpp"
#include "func/operators.hpp"
#include "func/root.hpp"

#include <gtest/gtest.h>

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

// Ноль итераций возвращает начальную точку.
TEST(Root, ZeroIterationsReturnsStart) {
  const func::TFunctionFactory factory;
  const func::TFunction shifted = *factory.Create("ident") - *factory.Create("const", 2.0);
  EXPECT_DOUBLE_EQ(func::FindRoot(shifted, 0.0, 0, 1.0), 0.0);
}

// Один шаг с шагом 1 для x - 2 попадает в корень 2.
TEST(Root, OneStepReachesLinearRoot) {
  const func::TFunctionFactory factory;
  const func::TFunction shifted = *factory.Create("ident") - *factory.Create("const", 2.0);
  EXPECT_DOUBLE_EQ(func::FindRoot(shifted, 0.0, 1, 1.0), 2.0);
  EXPECT_DOUBLE_EQ(func::FindRoot(shifted, 5.0, 1, 1.0), 2.0);
}

// Спуск для x^2 - 4 с двух сторон приходит к 2 и к -2.
TEST(Root, DescendsToSquareRoot) {
  const func::TFunctionFactory factory;
  const func::TFunction equation =
      *factory.Create("power", 2) - *factory.Create("const", 4.0);
  EXPECT_NEAR(func::FindRoot(equation, 3.0, 80, 0.05), 2.0, 1e-6);
  EXPECT_NEAR(func::FindRoot(equation, -3.0, 80, 0.05), -2.0, 1e-6);
}

// Отрицательное число итераций печатает предупреждение и бросает исключение.
TEST(Root, NegativeIterationsAreReported) {
  const func::TFunctionFactory factory;
  const func::TFunction shifted =
      *factory.Create("ident") - *factory.Create("const", 2.0);
  std::ostringstream captured;
  const auto old = std::cerr.rdbuf(captured.rdbuf());
  bool threw = false;
  try {
    func::FindRoot(shifted, 0.0, -1, 1.0);
  } catch (const std::logic_error& error) {
    threw = true;
    EXPECT_NE(std::string(error.what()).find("итерац"), std::string::npos);
  }
  std::cerr.rdbuf(old);
  EXPECT_TRUE(threw);
  EXPECT_NE(captured.str().find("Предупреждение"), std::string::npos);
}
