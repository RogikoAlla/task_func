#pragma once

#include "func/creator.hpp"

#include <memory>
#include <string>

namespace func {

// Создатель тождественной функции f(x) = x.
class TIdentCreator : public ICreator {
 public:
  // Параметра быть не должно. Значение x, производная 1, строка "x".
  TFunctionPtr Create(const TParam& param) const override {
    ParamAs<std::monostate>(
        param, "Тождественная функция ident не принимает параметр.");
    return std::make_shared<TFunction>(
        [](double x) { return x; }, [](double) { return 1.0; },
        [] { return std::string("x"); }, "ident");
  }
};

}  // namespace func
