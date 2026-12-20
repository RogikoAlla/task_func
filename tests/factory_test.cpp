#include "func/factory.hpp"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <memory>
#include <string>

namespace {

// Подставной создатель: тест проверяет, что фабрика вызывает Register.
class MockCreator : public func::ICreator {
 public:
  MOCK_METHOD(func::TFunctionPtr, Create, (const func::TParam&),
              (const, override));
};

// Собирает константу, которую вернёт подставной создатель.
func::TFunctionPtr MakeConstant(double value) {
  return std::make_shared<func::TFunction>(
      [value](double) { return value; }, [](double) { return 0.0; },
      [value] { return std::to_string(value); }, "mock");
}

}  // namespace

// Неизвестное имя бросает исключение при любом виде Create.
TEST(Factory, UnknownTypeThrows) {
  const func::TFunctionFactory factory;
  EXPECT_THROW(factory.Create("missing"), std::logic_error);
  EXPECT_THROW(factory.Create("missing", 1.0), std::logic_error);
  EXPECT_THROW(factory.Create("missing", std::vector<double>{1.0}),
               std::logic_error);
}

// Фабрика вызывает зарегистрированного создателя и отдаёт его результат.
TEST(Factory, CallsRegisteredCreator) {
  func::TFunctionFactory factory;
  auto creator = std::make_shared<MockCreator>();
  const func::TFunctionPtr produced = MakeConstant(4.0);
  EXPECT_CALL(*creator, Create(testing::_)).WillOnce(testing::Return(produced));
  factory.Register("mock", creator);

  const func::TFunctionPtr got = factory.Create("mock");
  EXPECT_EQ(got, produced);
  EXPECT_DOUBLE_EQ((*got)(10.0), 4.0);
}
