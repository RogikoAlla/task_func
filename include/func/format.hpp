#pragma once

#include <cmath>
#include <sstream>
#include <string>

namespace func {

// Печатает число для ToString: целое без дробной части, иначе 6 знаков.
inline std::string FormatNumber(double value) {
  if (std::isfinite(value) && std::abs(value) <= 1e15 &&
      std::floor(value) == value) {
    return std::to_string(static_cast<long long>(value));
  }
  std::ostringstream out;
  out.setf(std::ios::fixed);
  out.precision(6);
  out << value;
  return out.str();
}

}  // namespace func
