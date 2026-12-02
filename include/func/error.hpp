#pragma once

#include <iostream>
#include <stdexcept>
#include <string>

namespace func {

[[noreturn]] inline void ReportError(const std::string& message) {
  std::cerr << "Предупреждение: " << message << '\n';
  throw std::logic_error(message);
}

inline void ReportWarning(const std::string& message) {
  std::cerr << "Предупреждение: " << message << '\n';
}

}  // namespace func
