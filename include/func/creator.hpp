#pragma once

#include "func/function.hpp"

#include <memory>
#include <stdexcept>
#include <variant>
#include <vector>

namespace func {

using TParam = std::variant<std::monostate, double, std::vector<double>>;

template <class T>
const T& ParamAs(const TParam& param) {
  const T* value = std::get_if<T>(&param);
  if (value == nullptr) {
    throw std::logic_error("invalid parameter");
  }
  return *value;
}

class ICreator {
 public:
  virtual ~ICreator() = default;
  virtual TFunctionPtr Create(const TParam& param) const = 0;
};

}  // namespace func
