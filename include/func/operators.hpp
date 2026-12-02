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

template <class ValueOp>
TFunction CombineWithDeriv(const TFunction& left, const TFunction& right,
                           ValueOp valueOp,
                           std::function<double(double)> deriv) {
  return TFunction(
      [left, right, valueOp](double x) { return valueOp(left(x), right(x)); },
      std::move(deriv), [] { return std::string("(expr)"); }, "expression");
}

}  // namespace detail

template <class L, class R>
TFunction operator+(const L& lhs, const R& rhs) {
  const auto operands = detail::CheckedOperands(lhs, rhs);
  const TFunction left = operands.first;
  const TFunction right = operands.second;
  return detail::CombineWithDeriv(
      left, right, std::plus<double>{}, [left, right](double x) {
        return left.GetDeriv(x) + right.GetDeriv(x);
      });
}

template <class L, class R>
TFunction operator-(const L& lhs, const R& rhs) {
  const auto operands = detail::CheckedOperands(lhs, rhs);
  const TFunction left = operands.first;
  const TFunction right = operands.second;
  return detail::CombineWithDeriv(
      left, right, std::minus<double>{}, [left, right](double x) {
        return left.GetDeriv(x) - right.GetDeriv(x);
      });
}

template <class L, class R>
TFunction operator*(const L& lhs, const R& rhs) {
  const auto operands = detail::CheckedOperands(lhs, rhs);
  const TFunction left = operands.first;
  const TFunction right = operands.second;
  return detail::CombineWithDeriv(
      left, right, std::multiplies<double>{}, [left, right](double x) {
        return left.GetDeriv(x) * right(x) + left(x) * right.GetDeriv(x);
      });
}

template <class L, class R>
TFunction operator/(const L& lhs, const R& rhs) {
  const auto operands = detail::CheckedOperands(lhs, rhs);
  const TFunction left = operands.first;
  const TFunction right = operands.second;
  return detail::CombineWithDeriv(
      left, right, std::divides<double>{}, [left, right](double x) {
        const double denominator = right(x);
        return (left.GetDeriv(x) * denominator - left(x) * right.GetDeriv(x)) /
               (denominator * denominator);
      });
}

}  // namespace func
