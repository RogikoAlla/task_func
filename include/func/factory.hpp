#pragma once

#include "func/creator.hpp"

#include <map>
#include <memory>
#include <string>
#include <vector>

namespace func {

// Фабрика: по строковому имени создаёт функцию.
class TFunctionFactory {
 public:
  // Регистрирует встроенные виды: ident, const, power, exp, polynomial.
  TFunctionFactory();

  // Добавляет или заменяет создателя для имени type.
  void Register(const std::string& type, std::shared_ptr<ICreator> creator);

  // Создаёт функцию без параметра.
  TFunctionPtr Create(const std::string& type) const;
  // Создаёт функцию с одним числом: константа или показатель степени.
  TFunctionPtr Create(const std::string& type, double param) const;
  // Создаёт полином по коэффициентам, свободный член первый.
  TFunctionPtr Create(const std::string& type,
                      std::vector<double> coefficients) const;

 private:
  // Кладёт в реестр пять встроенных создателей.
  void RegisterAll();
  // Ищет создателя по имени и просит его собрать функцию.
  TFunctionPtr CreateWith(const std::string& type, const TParam& param) const;

  std::map<std::string, std::shared_ptr<ICreator>> creators_;
};

}  // namespace func
