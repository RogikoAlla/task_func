#pragma once

#include "func/creator.hpp"

#include <map>
#include <memory>
#include <string>
#include <vector>

namespace func {

class TFunctionFactory {
 public:
  TFunctionFactory();

  void Register(const std::string& type, std::shared_ptr<ICreator> creator);

  TFunctionPtr Create(const std::string& type) const;
  TFunctionPtr Create(const std::string& type, double param) const;
  TFunctionPtr Create(const std::string& type,
                      std::vector<double> coefficients) const;

 private:
  void RegisterAll();
  TFunctionPtr CreateWith(const std::string& type, const TParam& param) const;

  std::map<std::string, std::shared_ptr<ICreator>> creators_;
};

}  // namespace func
