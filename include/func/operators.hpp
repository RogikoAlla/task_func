#pragma once

#include "func/error.hpp"
#include "func/function.hpp"

#include <functional>
#include <string>
#include <utility>

namespace func {
namespace detail {

// Если аргумент — TFunction, возвращает указатель на него.
inline const TFunction* AsFunction(const TFunction& function) {
  return &function;
}

// Для любого другого типа возвращает пустой указатель.
template <class T>
const TFunction* AsFunction(const T&) {
  return nullptr;
}

// Копирует оба операнда, если оба — TFunction. Иначе бросает исключение.
template <class L, class R>
std::pair<TFunction, TFunction> CheckedOperands(const L& lhs, const R& rhs) {
  const TFunction* left = AsFunction(lhs);
  const TFunction* right = AsFunction(rhs);
  if (left == nullptr || right == nullptr) {
    ReportError(
        "Недопустимый операнд в арифметическом выражении. "
        "Нужен объект TFunction, а не строка, число или указатель.");
  }
  return {*left, *right};
}

// Собирает выражение: значение через valueOp, производная уже посчитана в deriv.
template <class ValueOp>
TFunction CombineWithDeriv(const TFunction& left, const TFunction& right,
                           ValueOp valueOp,
                           std::function<double(double)> deriv) {
  return TFunction(
      [left, right, valueOp](double x) { return valueOp(left(x), right(x)); },
      std::move(deriv), [] { return std::string("(expr)"); }, "expression");
}

}  // namespace detail

// Сумма. Производная — сумма производных.
template <class L, class R>
TFunction operator+(const L& lhs, const R& rhs) {
  auto operands = detail::CheckedOperands(lhs, rhs);
  const TFunction left = std::move(operands.first);
  const TFunction right = std::move(operands.second);
  return detail::CombineWithDeriv(
      left, right, std::plus<double>{}, [left, right](double x) {
        return left.GetDeriv(x) + right.GetDeriv(x);
      });
}

// Разность. Производная — разность производных.
template <class L, class R>
TFunction operator-(const L& lhs, const R& rhs) {
  auto operands = detail::CheckedOperands(lhs, rhs);
  const TFunction left = std::move(operands.first);
  const TFunction right = std::move(operands.second);
  return detail::CombineWithDeriv(
      left, right, std::minus<double>{}, [left, right](double x) {
        return left.GetDeriv(x) - right.GetDeriv(x);
      });
}

// Произведение. Производная по правилу (f'g + fg').
template <class L, class R>
TFunction operator*(const L& lhs, const R& rhs) {
  auto operands = detail::CheckedOperands(lhs, rhs);
  const TFunction left = std::move(operands.first);
  const TFunction right = std::move(operands.second);
  return detail::CombineWithDeriv(
      left, right, std::multiplies<double>{}, [left, right](double x) {
        return left.GetDeriv(x) * right(x) + left(x) * right.GetDeriv(x);
      });
}

// Частное. При нулевом знаменателе печатает предупреждение и не бросает исключение.
template <class L, class R>
TFunction operator/(const L& lhs, const R& rhs) {
  auto operands = detail::CheckedOperands(lhs, rhs);
  const TFunction left = std::move(operands.first);
  const TFunction right = std::move(operands.second);
  return TFunction(
      [left, right](double x) {
        const double denominator = right(x);
        if (denominator == 0.0) {
          ReportWarning(
              "Деление на ноль: знаменатель в этой точке равен нулю.");
        }
        return left(x) / denominator;
      },
      [left, right](double x) {
        const double denominator = right(x);
        if (denominator == 0.0) {
          ReportWarning(
              "Производная частного не определена: знаменатель в этой точке "
              "равен нулю.");
        }
        // Правило частного: (f'g - fg') / g^2.
        return (left.GetDeriv(x) * denominator -
                left(x) * right.GetDeriv(x)) /
               (denominator * denominator);
      },
      [] { return std::string("(expr)"); }, "expression");
}

}  // namespace func
