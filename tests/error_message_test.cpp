#include "func/factory.hpp"
#include "func/operators.hpp"

#include <gtest/gtest.h>

#include <cmath>
#include <functional>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

// На время жизни объекта перехватывает вывод в std::cerr.
class CerrCapture {
 public:
  // Подменяет буфер cerr на свой поток.
  CerrCapture() : old_(std::cerr.rdbuf(stream_.rdbuf())) {}
  // Возвращает прежний буфер cerr.
  ~CerrCapture() { std::cerr.rdbuf(old_); }

  // Текст, который успели напечатать в cerr.
  std::string Text() const { return stream_.str(); }

 private:
  std::ostringstream stream_;
  std::streambuf* old_;
};

}  // namespace

// Неизвестное имя печатает предупреждение и бросает исключение с тем же текстом.
TEST(ErrorMessage, UnknownTypeIsPrintedAndThrown) {
  const func::TFunctionFactory factory;
  const CerrCapture capture;
  try {
    factory.Create("missing");
    FAIL() << "unknown type must throw";
  } catch (const std::logic_error& error) {
    const std::string text = error.what();
    EXPECT_NE(text.find("missing"), std::string::npos);
    EXPECT_NE(text.find("ident"), std::string::npos);
    EXPECT_NE(capture.Text().find("Предупреждение"), std::string::npos);
    EXPECT_NE(capture.Text().find(text), std::string::npos);
  }
}

// Проверяет, что вызов бросил исключение, а на экране есть предупреждение и кусок текста.
void ExpectReported(const std::function<void()>& action, const std::string& part) {
  const CerrCapture capture;
  bool threw = false;
  try {
    action();
  } catch (const std::logic_error& error) {
    threw = true;
    const std::string text = error.what();
    EXPECT_NE(text.find(part), std::string::npos);
    EXPECT_NE(capture.Text().find("Предупреждение"), std::string::npos);
    EXPECT_NE(capture.Text().find(text), std::string::npos);
  }
  EXPECT_TRUE(threw);
}

// Неверный параметр каждого вида печатается и бросает исключение.
TEST(ErrorMessage, WrongParameterIsPrintedAndThrown) {
  const func::TFunctionFactory factory;
  ExpectReported([&] { factory.Create("ident", 1.0); }, "ident");
  ExpectReported([&] { factory.Create("exp", 1.0); }, "exp");
  ExpectReported([&] { factory.Create("const"); }, "const");
  ExpectReported([&] { factory.Create("power"); }, "power");
  ExpectReported([&] { factory.Create("polynomial", std::vector<double>{}); },
                 "коэффициент");
  ExpectReported([&] { factory.Create("polynomial", 2.0); }, "коэффициент");
}

// Плохой операнд арифметики печатается и бросает исключение.
TEST(ErrorMessage, BadOperandIsPrintedAndThrown) {
  const func::TFunctionFactory factory;
  const auto f = factory.Create("power", 2);
  const auto g =
      factory.Create("polynomial", std::vector<double>{7, 0, 3, 15});
  ExpectReported([&] { (void)(*f + "abc"); }, "операнд");
  ExpectReported([&] { (void)(*f + 1.0); }, "операнд");
  ExpectReported([&] { (void)(f + g); }, "операнд");
  ExpectReported([&] { (void)(*f - "abc"); }, "операнд");
  ExpectReported([&] { (void)(*f * "abc"); }, "операнд");
  ExpectReported([&] { (void)(*f / "abc"); }, "операнд");
}

// Деление на ноль и его производная только печатают предупреждение.
TEST(ErrorMessage, DivisionByZeroPrintsWarning) {
  const func::TFunctionFactory factory;
  const auto one = factory.Create("const", 1.0);
  const auto x = factory.Create("ident");
  const func::TFunction quotient = *one / *x;

  const CerrCapture valueCapture;
  EXPECT_NO_THROW(quotient(0.0));
  EXPECT_TRUE(std::isinf(quotient(0.0)));
  EXPECT_NE(valueCapture.Text().find("Деление на ноль"), std::string::npos);

  const CerrCapture derivCapture;
  EXPECT_NO_THROW(quotient.GetDeriv(0.0));
  EXPECT_TRUE(std::isinf(quotient.GetDeriv(0.0)));
  EXPECT_NE(derivCapture.Text().find("Производная частного"),
            std::string::npos);
}
