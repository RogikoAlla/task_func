#pragma once

#include "func/function.hpp"

namespace func {

inline double FindRoot(const TFunction& function, double start, int iterations,
                       double step) {
  double x = start;
  for (int i = 0; i < iterations; ++i) {
    x -= step * function(x) * function.GetDeriv(x);
  }
  return x;
}

}  // namespace func
