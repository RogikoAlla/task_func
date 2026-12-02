#pragma once

#include "func/function.hpp"

#include <memory>
#include <variant>
#include <vector>

namespace func {

using TParam = std::variant<std::monostate, double, std::vector<double>>;

class ICreator {
 public:
  virtual ~ICreator() = default;
  virtual TFunctionPtr Create(const TParam& param) const = 0;
};

}  // namespace func
