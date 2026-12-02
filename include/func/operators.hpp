#pragma once

#include "func/function.hpp"

#include <functional>
#include <stdexcept>
#include <string>
#include <utility>

namespace func {
namespace detail {

inline const TFunction* AsFunction(const TFunction& function) {
  return &function;
}

template <class T>
const TFunction* AsFunction(const T&) {
  return nullptr;
}

template <class L, class R>
std::pair<TFunction, TFunction> CheckedOperands(const L& lhs, const R& rhs) {
  const TFunction* left = AsFunction(lhs);
  const TFunction* right = AsFunction(rhs);
  if (left == nullptr || right == nullptr) {
    throw std::logic_error("unsupported operand type");
  }
  return {*left, *right};
}

inline TFunction MakeExpression(std::function<double(double)> value) {
  return TFunction(
      std::move(value),
      [](double) -> double {
        throw std::logic_error("derivative of expression is not available");
      },
      [] { return std::string("(expr)"); }, "expression");
}

}  // namespace detail

template <class L, class R>
TFunction operator+(const L& lhs, const R& rhs) {
  auto [left, right] = detail::CheckedOperands(lhs, rhs);
  return detail::MakeExpression(
      [left, right](double x) { return left(x) + right(x); });
}

}  // namespace func
