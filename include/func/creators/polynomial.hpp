#pragma once

#include "func/creator.hpp"
#include "func/format.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

namespace func {
namespace detail {

// Считает полином схемой Горнера. coeffs[0] — свободный член.
inline double Horner(const std::vector<double>& coeffs, double x) {
  double result = 0.0;
  for (std::size_t i = coeffs.size(); i > 0; --i) {
    result = result * x + coeffs[i - 1];
  }
  return result;
}

// Собирает строку вида "7 + 0*x + 3*x^2 + 15*x^3".
inline std::string FormatPolynomial(const std::vector<double>& coeffs) {
  std::string result;
  for (std::size_t i = 0; i < coeffs.size(); ++i) {
    if (i > 0) {
      result += " + ";
    }
    result += FormatNumber(coeffs[i]);
    if (i == 1) {
      result += "*x";
    } else if (i > 1) {
      result += "*x^";
      result += std::to_string(i);
    }
  }
  return result;
}

}  // namespace detail

// Создатель полинома. Коэффициенты идут от свободного члена к старшей степени.
class TPolynomialCreator : public ICreator {
 public:
  // Пустой список коэффициентов запрещён. Производная — коэффициенты i * a[i].
  TFunctionPtr Create(const TParam& param) const override {
    const std::vector<double> coeffs = ParamAs<std::vector<double>>(
        param,
        "Полиному polynomial нужен список коэффициентов, начиная со свободного члена.");
    if (coeffs.empty()) {
      ReportError("У полинома не заданы коэффициенты.");
    }
    std::vector<double> derivCoeffs;
    derivCoeffs.reserve(coeffs.size() - 1);
    for (std::size_t i = 1; i < coeffs.size(); ++i) {
      derivCoeffs.push_back(static_cast<double>(i) * coeffs[i]);
    }
    return std::make_shared<TFunction>(
        [coeffs](double x) { return detail::Horner(coeffs, x); },
        [derivCoeffs](double x) { return detail::Horner(derivCoeffs, x); },
        [coeffs] { return detail::FormatPolynomial(coeffs); }, "polynomial");
  }
};

}  // namespace func
