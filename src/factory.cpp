#include "func/factory.hpp"

#include "func/error.hpp"
#include "func/creators/constant.hpp"
#include "func/creators/exponential.hpp"
#include "func/creators/ident.hpp"
#include "func/creators/polynomial.hpp"
#include "func/creators/power.hpp"

#include <memory>
#include <string>
#include <utility>

namespace func {

// При создании фабрики сразу регистрирует встроенные виды.
TFunctionFactory::TFunctionFactory() { RegisterAll(); }

// Запоминает создателя под именем type. Повторная регистрация заменяет старого.
void TFunctionFactory::Register(const std::string& type,
                                std::shared_ptr<ICreator> creator) {
  creators_[type] = std::move(creator);
}

// Create без параметра: в реестр уходит пустой вариант.
TFunctionPtr TFunctionFactory::Create(const std::string& type) const {
  return CreateWith(type, std::monostate{});
}

// Create с числом: в реестр уходит double.
TFunctionPtr TFunctionFactory::Create(const std::string& type,
                                      double param) const {
  return CreateWith(type, param);
}

// Create со списком: в реестр уходит vector коэффициентов.
TFunctionPtr TFunctionFactory::Create(
    const std::string& type, std::vector<double> coefficients) const {
  return CreateWith(type, std::move(coefficients));
}

// Если имени нет в реестре, печатает предупреждение и бросает исключение.
TFunctionPtr TFunctionFactory::CreateWith(const std::string& type,
                                          const TParam& param) const {
  const auto found = creators_.find(type);
  if (found == creators_.end()) {
    ReportError("Неизвестный тип функции \"" + type +
                "\". Допустимы ident, const, power, exp и polynomial.");
  }
  return found->second->Create(param);
}

// Одна строка на вид. Новый вид добавляется сюда и новым заголовком.
void TFunctionFactory::RegisterAll() {
  Register("ident", std::make_shared<TIdentCreator>());
  Register("const", std::make_shared<TConstCreator>());
  Register("power", std::make_shared<TPowerCreator>());
  Register("exp", std::make_shared<TExpCreator>());
  Register("polynomial", std::make_shared<TPolynomialCreator>());
}

}  // namespace func
