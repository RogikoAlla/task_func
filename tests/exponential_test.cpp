#include "func/factory.hpp"

#include <gtest/gtest.h>

#include <cmath>

// e^x: значение и производная совпадают.
TEST(Exponential, ValueMatchesDerivative) {
  const func::TFunctionFactory factory;
  const func::TFunctionPtr f = factory.Create("exp");
  EXPECT_NEAR((*f)(0.0), 1.0, 1e-9);
  EXPECT_NEAR((*f)(1.0), std::exp(1.0), 1e-9);
  EXPECT_NEAR(f->GetDeriv(0.5), (*f)(0.5), 1e-9);
  EXPECT_EQ(f->ToString(), "e^x");
  EXPECT_EQ(f->Type(), "exp");
}

// exp не принимает параметр.
TEST(Exponential, RejectsParameter) {
  const func::TFunctionFactory factory;
  EXPECT_THROW(factory.Create("exp", 1.0), std::logic_error);
}
