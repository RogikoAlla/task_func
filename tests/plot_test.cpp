#include "func/factory.hpp"
#include "func/function.hpp"
#include "func/plot.hpp"

#include <gtest/gtest.h>

#include <fstream>
#include <limits>
#include <string>

namespace {

std::string ReadFile(const std::string& path) {
  std::ifstream in(path, std::ios::binary);
  return std::string(std::istreambuf_iterator<char>(in), {});
}

}  // namespace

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

  std::remove("plot_ident.svg");
  std::remove("plot_ident_again.svg");
}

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

TEST(Plot, DropsValuesAboveThresholdFromRange) {
  const func::TFunction spike(
      [](double x) { return x == 2.0 ? 100.0 : 0.0; }, [](double) { return 0.0; },
      [] { return std::string("spike"); }, "expression");
  func::PlotSvg(spike, 0.0, 3.0, 4, "plot_spike.svg", 10.0, 200, 200);
  const std::string text = ReadFile("plot_spike.svg");

  EXPECT_NE(text.find("points=\"40.000000,100.000000 80.000000,100.000000\""),
            std::string::npos);
  EXPECT_EQ(text.find("160.000000"), std::string::npos);

  std::remove("plot_spike.svg");
}
