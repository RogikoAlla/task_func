#pragma once

#include <functional>
#include <memory>
#include <string>
#include <utility>

namespace func {

class TFunction {
 public:
  TFunction(std::function<double(double)> value,
            std::function<double(double)> deriv,
            std::function<std::string()> toString, std::string type);

  double operator()(double x) const;
  double GetDeriv(double x) const;
  std::string ToString() const;
  const std::string& Type() const;

 private:
  std::function<double(double)> value_;
  std::function<double(double)> deriv_;
  std::function<std::string()> toString_;
  std::string type_;
};

inline TFunction::TFunction(std::function<double(double)> value,
                            std::function<double(double)> deriv,
                            std::function<std::string()> toString,
                            std::string type)
    : value_(std::move(value)),
      deriv_(std::move(deriv)),
      toString_(std::move(toString)),
      type_(std::move(type)) {}

inline double TFunction::operator()(double x) const { return value_(x); }

inline double TFunction::GetDeriv(double x) const { return deriv_(x); }

inline std::string TFunction::ToString() const { return toString_(); }

inline const std::string& TFunction::Type() const { return type_; }

using TFunctionPtr = std::shared_ptr<TFunction>;

}  // namespace func
