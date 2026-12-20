#pragma once

#include <functional>
#include <memory>
#include <string>
#include <utility>

namespace func {

// Функция как значение: хранит значение, производную, строку и метку вида.
class TFunction {
 public:
  // Собирает функцию из трёх функторов и метки вида.
  TFunction(std::function<double(double)> value,
            std::function<double(double)> deriv,
            std::function<std::string()> toString, std::string type);

  // Значение функции в точке x.
  double operator()(double x) const;
  // Производная в точке x.
  double GetDeriv(double x) const;
  // Текстовая запись функции.
  std::string ToString() const;
  // Метка вида: ident, const, power, exp, polynomial или expression.
  const std::string& Type() const;

 private:
  std::function<double(double)> value_;
  std::function<double(double)> deriv_;
  std::function<std::string()> toString_;
  std::string type_;
};

// Кладёт переданные функторы и метку внутрь объекта.
inline TFunction::TFunction(std::function<double(double)> value,
                            std::function<double(double)> deriv,
                            std::function<std::string()> toString,
                            std::string type)
    : value_(std::move(value)),
      deriv_(std::move(deriv)),
      toString_(std::move(toString)),
      type_(std::move(type)) {}

// Вызывает сохранённый функтор значения.
inline double TFunction::operator()(double x) const { return value_(x); }

// Вызывает сохранённый функтор производной.
inline double TFunction::GetDeriv(double x) const { return deriv_(x); }

// Вызывает сохранённый функтор строки.
inline std::string TFunction::ToString() const { return toString_(); }

// Возвращает метку вида.
inline const std::string& TFunction::Type() const { return type_; }

// Указатель, которым владеет клиент после Create.
using TFunctionPtr = std::shared_ptr<TFunction>;

}  // namespace func
