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

TFunctionFactory::TFunctionFactory() { RegisterAll(); }

void TFunctionFactory::Register(const std::string& type,
                                std::shared_ptr<ICreator> creator) {
  creators_[type] = std::move(creator);
}

TFunctionPtr TFunctionFactory::Create(const std::string& type) const {
  return CreateWith(type, std::monostate{});
}

TFunctionPtr TFunctionFactory::Create(const std::string& type,
                                      double param) const {
  return CreateWith(type, param);
}

TFunctionPtr TFunctionFactory::Create(
    const std::string& type, std::vector<double> coefficients) const {
  return CreateWith(type, std::move(coefficients));
}

TFunctionPtr TFunctionFactory::CreateWith(const std::string& type,
                                          const TParam& param) const {
  const auto found = creators_.find(type);
  if (found == creators_.end()) {
    ReportError("Неизвестный тип функции \"" + type +
                "\". Допустимы ident, const, power, exp и polynomial.");
  }
  return found->second->Create(param);
}

void TFunctionFactory::RegisterAll() {
  Register("ident", std::make_shared<TIdentCreator>());
  Register("const", std::make_shared<TConstCreator>());
  Register("power", std::make_shared<TPowerCreator>());
  Register("exp", std::make_shared<TExpCreator>());
  Register("polynomial", std::make_shared<TPolynomialCreator>());
}

}  // namespace func
