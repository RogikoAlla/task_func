#pragma once

#include "func/creator.hpp"
#include "func/format.hpp"

#include <cmath>
#include <memory>
#include <string>

namespace func {

// Создатель степени f(x) = x^exponent.
class TPowerCreator : public ICreator {
 public:
  // Нужен числовой показатель. Производная: exponent * x^(exponent - 1).
  TFunctionPtr Create(const TParam& param) const override {
    const double exponent = ParamAs<double>(
        param, "Степенной функции power нужен числовой показатель.");
    return std::make_shared<TFunction>(
        [exponent](double x) { return std::pow(x, exponent); },
        [exponent](double x) {
          return exponent * std::pow(x, exponent - 1.0);
        },
        [exponent] { return "x^" + FormatNumber(exponent); }, "power");
  }
};

}  // namespace func
