#pragma once

#include "func/creator.hpp"

#include <cmath>
#include <memory>
#include <string>

namespace func {

// Создатель экспоненты f(x) = e^x.
class TExpCreator : public ICreator {
 public:
  // Параметра быть не должно. Производная совпадает со значением.
  TFunctionPtr Create(const TParam& param) const override {
    ParamAs<std::monostate>(param,
                            "Экспонента exp не принимает параметр.");
    return std::make_shared<TFunction>(
        [](double x) { return std::exp(x); },
        [](double x) { return std::exp(x); },
        [] { return std::string("e^x"); }, "exp");
  }
};

}  // namespace func
