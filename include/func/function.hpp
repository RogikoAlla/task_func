#pragma once

#include <functional>
#include <utility>

namespace func {

class TFunction {
 public:
  explicit TFunction(std::function<double(double)> value);

  double operator()(double x) const;

 private:
  std::function<double(double)> value_;
};

inline TFunction::TFunction(std::function<double(double)> value)
    : value_(std::move(value)) {}

inline double TFunction::operator()(double x) const { return value_(x); }

}  // namespace func
