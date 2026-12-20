#pragma once

#include "func/error.hpp"
#include "func/function.hpp"

namespace func {

// Ищет корень f(x) = 0 спуском по градиенту половины квадрата f.
// Шагов ровно iterations. Ноль итераций возвращает start.
inline double FindRoot(const TFunction& function, double start, int iterations,
                       double step) {
  if (iterations < 0) {
    ReportError(
        "Число итераций градиентного спуска не может быть отрицательным.");
  }
  double x = start;
  for (int i = 0; i < iterations; ++i) {
    // Сдвиг против градиента: шаг * f(x) * f'(x).
    x -= step * function(x) * function.GetDeriv(x);
  }
  return x;
}

}  // namespace func
