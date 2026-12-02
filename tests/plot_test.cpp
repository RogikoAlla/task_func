#include "func/factory.hpp"
#include "func/plot.hpp"

#include <gtest/gtest.h>

#include <fstream>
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
