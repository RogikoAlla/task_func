#pragma once

#include "func/creator.hpp"
#include "func/format.hpp"

#include <memory>
#include <string>

namespace func {

// Создатель константы f(x) = value.
class TConstCreator : public ICreator {
 public:
  // Нужно одно число. Значение всегда value, производная 0.
  TFunctionPtr Create(const TParam& param) const override {
    const double value = ParamAs<double>(
        param, "Константе const нужно одно вещественное число.");
    return std::make_shared<TFunction>(
        [value](double) { return value; }, [](double) { return 0.0; },
        [value] { return FormatNumber(value); }, "const");
  }
};

}  // namespace func
