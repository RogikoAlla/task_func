#include "func/factory.hpp"
#include "func/operators.hpp"
#include "func/plot.hpp"
#include "func/root.hpp"

#include <iostream>

#ifdef _WIN32
#include <windows.h>
#endif

// Показывает графики x^2 и x^2 - 4 и ищет корни уравнения x^2 = 4.
int main() {
#ifdef _WIN32
  // Чтобы русский текст в консоли Windows читался.
  SetConsoleOutputCP(CP_UTF8);
  SetConsoleCP(CP_UTF8);
#endif

  func::TFunctionFactory factory;
  auto power = factory.Create("power", 2.0);
  auto four = factory.Create("const", 4.0);
  const func::TFunction equation = *power - *four;

  func::PlotSvg(*power, -2.0, 2.0, 200, "x2.svg");
  func::PlotSvg(equation, -3.0, 3.0, 200, "x2_minus_4.svg");

  const double fromRight = func::FindRoot(equation, 3.0, 80, 0.05);
  const double fromLeft = func::FindRoot(equation, -3.0, 80, 0.05);
  std::cout << "x^2 - 4, старт 3: " << fromRight
            << ", значение " << equation(fromRight) << '\n';
  std::cout << "x^2 - 4, старт -3: " << fromLeft
            << ", значение " << equation(fromLeft) << '\n';
}
