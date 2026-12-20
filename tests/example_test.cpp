#include "func/factory.hpp"

#include <gtest/gtest.h>

#include <string>
#include <vector>

// Пример из задания: указатели в vector, ToString и значения в точке 10.
TEST(Example, EvaluatesCreatedFunctionsAtPoint) {
  func::TFunctionFactory factory;
  std::vector<func::TFunctionPtr> cont;
  auto f = factory.Create("power", 2);
  cont.push_back(f);
  auto g = factory.Create("polynomial", std::vector<double>{7, 0, 3, 15});
  cont.push_back(g);

  const std::vector<std::string> expectedStrings = {
      "x^2", "7 + 0*x + 3*x^2 + 15*x^3"};
  const std::vector<double> expectedAtTen = {100.0, 15307.0};
  ASSERT_EQ(cont.size(), expectedStrings.size());
  for (std::size_t i = 0; i < cont.size(); ++i) {
    const func::TFunctionPtr ptr = cont[i];
    EXPECT_EQ(ptr->ToString(), expectedStrings[i]);
    EXPECT_DOUBLE_EQ((*ptr)(10.0), expectedAtTen[i]);
  }
  EXPECT_DOUBLE_EQ(f->GetDeriv(3.0), 6.0);
}
