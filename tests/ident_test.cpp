#include "func/factory.hpp"

#include <gtest/gtest.h>

#include <vector>

TEST(Ident, ValueDerivativeAndString) {
  const func::TFunctionFactory factory;
  const func::TFunctionPtr f = factory.Create("ident");
  EXPECT_DOUBLE_EQ((*f)(10.0), 10.0);
  EXPECT_DOUBLE_EQ((*f)(-4.0), -4.0);
  EXPECT_DOUBLE_EQ(f->GetDeriv(3.0), 1.0);
  EXPECT_EQ(f->ToString(), "x");
  EXPECT_EQ(f->Type(), "ident");
}

TEST(Ident, RejectsParameter) {
  const func::TFunctionFactory factory;
  EXPECT_THROW(factory.Create("ident", 1.0), std::logic_error);
  EXPECT_THROW(factory.Create("ident", std::vector<double>{1.0}),
               std::logic_error);
}
