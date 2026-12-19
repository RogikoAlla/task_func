#pragma once

#include "func/error.hpp"
#include "func/function.hpp"

#include <memory>
#include <string>
#include <variant>
#include <vector>

namespace func {

// Параметр Create: пусто, одно число или список коэффициентов.
using TParam = std::variant<std::monostate, double, std::vector<double>>;

// Достаёт параметр нужного типа. Иначе печатает message и бросает исключение.
template <class T>
const T& ParamAs(const TParam& param, const std::string& message) {
  const T* value = std::get_if<T>(&param);
  if (value == nullptr) {
    ReportError(message);
  }
  return *value;
}

// Общий интерфейс создателя одного вида функции.
class ICreator {
 public:
  ICreator() = default;
  virtual ~ICreator() = default;
  // Копировать создателя нельзя: у базы виртуальный метод.
  ICreator(const ICreator&) = delete;
  ICreator& operator=(const ICreator&) = delete;

  // Собирает функцию по параметру. Неверный параметр даёт исключение.
  virtual TFunctionPtr Create(const TParam& param) const = 0;
};

}  // namespace func
