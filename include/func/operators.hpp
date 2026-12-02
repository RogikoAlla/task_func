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

template <class Op>
TFunction Combine(const TFunction& left, const TFunction& right, Op op) {
  return MakeExpression(
      [left, right, op](double x) { return op(left(x), right(x)); });
}

}  // namespace detail

template <class L, class R>
TFunction operator+(const L& lhs, const R& rhs) {
  const auto operands = detail::CheckedOperands(lhs, rhs);
  return detail::Combine(operands.first, operands.second, std::plus<double>{});
}

template <class L, class R>
TFunction operator-(const L& lhs, const R& rhs) {
  const auto operands = detail::CheckedOperands(lhs, rhs);
  return detail::Combine(operands.first, operands.second, std::minus<double>{});
}

template <class L, class R>
TFunction operator*(const L& lhs, const R& rhs) {
  const auto operands = detail::CheckedOperands(lhs, rhs);
  return detail::Combine(operands.first, operands.second,
                         std::multiplies<double>{});
}

template <class L, class R>
TFunction operator/(const L& lhs, const R& rhs) {
  const auto operands = detail::CheckedOperands(lhs, rhs);
  return detail::Combine(operands.first, operands.second,
                         std::divides<double>{});
}

}  // namespace func
