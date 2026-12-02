#include "func/factory.hpp"

#include <gtest/gtest.h>

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {

class CerrCapture {
 public:
  CerrCapture() : old_(std::cerr.rdbuf(stream_.rdbuf())) {}
  ~CerrCapture() { std::cerr.rdbuf(old_); }

  std::string Text() const { return stream_.str(); }

 private:
  std::ostringstream stream_;
  std::streambuf* old_;
};

}  // namespace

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
