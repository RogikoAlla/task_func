#include "func/factory.hpp"
#include "func/function.hpp"
#include "func/plot.hpp"

#include <gtest/gtest.h>

#include <cstdio>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>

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

// Читает файл целиком, без преобразования переводов строки.
std::string ReadFile(const std::string& path) {
  std::ifstream in(path, std::ios::binary);
  return std::string(std::istreambuf_iterator<char>(in), {});
}

}  // namespace

// График ident совпадает при повторной записи и содержит оси с числами.
TEST(Plot, WritesDeterministicLineForIdentity) {
  const func::TFunctionFactory factory;
  const auto f = factory.Create("ident");
  func::PlotSvg(*f, 0.0, 2.0, 3, "plot_ident.svg", 10.0, 200, 200);
  const std::string first = ReadFile("plot_ident.svg");
  func::PlotSvg(*f, 0.0, 2.0, 3, "plot_ident_again.svg", 10.0, 200, 200);
  const std::string second = ReadFile("plot_ident_again.svg");

  EXPECT_EQ(first, second);
  EXPECT_EQ(first.find('\r'), std::string::npos);
  EXPECT_NE(first.find("width=\"200\""), std::string::npos);
  EXPECT_NE(
      first.find(
          "points=\"40.000000,160.000000 100.000000,100.000000 160.000000,40.000000\""),
      std::string::npos);
  EXPECT_EQ(first.find("polyline"), first.rfind("polyline"));
  EXPECT_NE(first.find("<line "), std::string::npos);
  EXPECT_NE(first.find(">0<"), std::string::npos);
  EXPECT_NE(first.find(">2<"), std::string::npos);

  std::remove("plot_ident.svg");
  std::remove("plot_ident_again.svg");
}

// Бесконечность в середине выборки даёт две отдельные ломаные.
TEST(Plot, SplitsLineAroundNonFiniteValue) {
  const func::TFunction broken(
      [](double x) {
        return x == 0.0 ? std::numeric_limits<double>::infinity() : x;
      },
      [](double) { return 0.0; }, [] { return std::string("broken"); },
      "expression");
  func::PlotSvg(broken, -1.0, 1.0, 5, "plot_broken.svg", 10.0, 200, 200);
  const std::string text = ReadFile("plot_broken.svg");

  EXPECT_NE(
      text.find("points=\"40.000000,160.000000 70.000000,130.000000\""),
      std::string::npos);
  EXPECT_NE(text.find("points=\"130.000000,70.000000 160.000000,40.000000\""),
            std::string::npos);
  EXPECT_NE(text.find("polyline"), text.rfind("polyline"));

  std::remove("plot_broken.svg");
}

// Выброс выше порога не попадает в линию и не задаёт масштаб.
TEST(Plot, DropsValuesAboveThresholdFromRange) {
  const func::TFunction spike(
      [](double x) { return x == 2.0 ? 100.0 : 0.0; }, [](double) { return 0.0; },
      [] { return std::string("spike"); }, "expression");
  func::PlotSvg(spike, 0.0, 3.0, 4, "plot_spike.svg", 10.0, 200, 200);
  const std::string text = ReadFile("plot_spike.svg");

  EXPECT_NE(text.find("points=\"40.000000,100.000000 80.000000,100.000000\""),
            std::string::npos);
  EXPECT_EQ(text.find("<polyline"), text.rfind("<polyline"));

  std::remove("plot_spike.svg");
}

// Если рисовать нечего, остаётся рамка без ломаной.
TEST(Plot, WritesFrameWhenNothingIsDrawable) {
  const func::TFunction empty(
      [](double) { return std::numeric_limits<double>::quiet_NaN(); },
      [](double) { return 0.0; }, [] { return std::string("empty"); },
      "expression");
  func::PlotSvg(empty, -1.0, 1.0, 4, "plot_empty.svg");
  const std::string text = ReadFile("plot_empty.svg");

  EXPECT_NE(text.find("<rect "), std::string::npos);
  EXPECT_EQ(text.find("polyline"), std::string::npos);

  std::remove("plot_empty.svg");
}

// Плохие аргументы графика печатают предупреждение и бросают исключение.
TEST(Plot, RejectsBadArgumentsWithWarning) {
  const func::TFunctionFactory factory;
  const auto f = factory.Create("ident");
  const CerrCapture capture;

  EXPECT_THROW(func::PlotSvg(*f, 0.0, 1.0, 1, "plot_bad.svg"), std::logic_error);
  EXPECT_THROW(func::PlotSvg(*f, 1.0, 1.0, 2, "plot_bad.svg"), std::logic_error);
  EXPECT_THROW(func::PlotSvg(*f, 0.0, 1.0, 2, "plot_bad.svg", -1.0),
               std::logic_error);
  EXPECT_THROW(func::PlotSvg(*f, 0.0, 1.0, 2, "plot_bad.svg", 1.0, 80, 200),
               std::logic_error);
  EXPECT_THROW(func::PlotSvg(*f, 0.0, 1.0, 2, "missing_dir/plot.svg"),
               std::logic_error);
  EXPECT_THROW(func::PlotSvg(*f, std::numeric_limits<double>::quiet_NaN(), 1.0,
                             2, "plot_bad.svg"),
               std::logic_error);
  EXPECT_THROW(
      func::PlotSvg(*f, 0.0, 1.0, 2, "plot_bad.svg",
                    std::numeric_limits<double>::infinity()),
      std::logic_error);
  EXPECT_NE(capture.Text().find("Предупреждение"), std::string::npos);
  EXPECT_EQ(std::ifstream("plot_bad.svg").good(), false);
}
