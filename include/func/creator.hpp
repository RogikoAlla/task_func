#pragma once

#include "func/error.hpp"
#include "func/function.hpp"

#include <memory>
#include <string>
#include <variant>
#include <vector>

namespace func {

using TParam = std::variant<std::monostate, double, std::vector<double>>;

template <class T>
const T& ParamAs(const TParam& param, const std::string& message) {
  const T* value = std::get_if<T>(&param);
  if (value == nullptr) {
    ReportError(message);
  }
  return *value;
}

class ICreator {
 public:
  ICreator() = default;
  virtual ~ICreator() = default;
  ICreator(const ICreator&) = delete;
  ICreator& operator=(const ICreator&) = delete;

  virtual TFunctionPtr Create(const TParam& param) const = 0;
};

}  // namespace func
