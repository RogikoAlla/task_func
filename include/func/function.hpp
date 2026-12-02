#pragma once

#include <functional>
#include <utility>

namespace func {

class TFunction {
 public:
  TFunction(std::function<double(double)> value,
            std::function<double(double)> deriv);

  double operator()(double x) const;
  double GetDeriv(double x) const;

 private:
  std::function<double(double)> value_;
  std::function<double(double)> deriv_;
};

inline TFunction::TFunction(std::function<double(double)> value,
                            std::function<double(double)> deriv)
    : value_(std::move(value)), deriv_(std::move(deriv)) {}

inline double TFunction::operator()(double x) const { return value_(x); }

inline double TFunction::GetDeriv(double x) const { return deriv_(x); }

}  // namespace func
