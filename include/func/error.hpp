#pragma once

#include <iostream>
#include <stdexcept>
#include <string>

namespace func {

// Печатает предупреждение и бросает std::logic_error с тем же текстом.
[[noreturn]] inline void ReportError(const std::string& message) {
  std::cerr << "Предупреждение: " << message << '\n';
  throw std::logic_error(message);
}

// Печатает предупреждение и не бросает исключение.
inline void ReportWarning(const std::string& message) {
  std::cerr << "Предупреждение: " << message << '\n';
}

}  // namespace func
