#pragma once

#include "func/error.hpp"
#include "func/function.hpp"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace func {
namespace detail {

// Отступ от края холста до осей, в пикселях.
inline constexpr int kPlotMargin = 40;

// Одна точка выборки. drawable — можно ли вести через неё линию.
struct PlotSample {
  double x;
  double y;
  bool drawable;
};

// Все точки графика и диапазон y по годным значениям.
struct PlotSeries {
  std::vector<PlotSample> samples;
  double yMin;
  double yMax;
};

// Проверяет аргументы графика. При ошибке печатает предупреждение и бросает исключение.
inline void RequirePlotArgs(double a, double b, int pointCount, double threshold,
                            int width, int height) {
  if (pointCount < 2) {
    ReportError("Число точек графика должно быть не меньше 2.");
  }
  if (!std::isfinite(a) || !std::isfinite(b) || !(a < b)) {
    ReportError("Границы отрезка должны быть конечными, левая меньше правой.");
  }
  if (!std::isfinite(threshold) || threshold < 0.0) {
    ReportError("Порог разрыва должен быть конечным и неотрицательным.");
  }
  if (width <= 2 * kPlotMargin || height <= 2 * kPlotMargin) {
    ReportError("Ширина и высота графика должны быть больше 80.");
  }
}

// Берёт pointCount точек на [a, b], оба конца входят.
// Негодная точка линию рвёт и ось y не растягивает.
inline PlotSeries SampleFunction(const TFunction& function, double a, double b,
                                 int pointCount, double threshold) {
  PlotSeries series;
  series.samples.reserve(static_cast<std::size_t>(pointCount));
  bool hasDrawable = false;
  series.yMin = 0.0;
  series.yMax = 0.0;
  for (int i = 0; i < pointCount; ++i) {
    const double x =
        a + (b - a) * static_cast<double>(i) / static_cast<double>(pointCount - 1);
    const double y = function(x);
    const bool drawable = std::isfinite(y) && std::abs(y) <= threshold;
    if (drawable) {
      if (!hasDrawable) {
        series.yMin = y;
        series.yMax = y;
        hasDrawable = true;
      } else {
        series.yMin = std::min(series.yMin, y);
        series.yMax = std::max(series.yMax, y);
      }
    }
    series.samples.push_back(PlotSample{x, y, drawable});
  }
  // Нет годных точек — ось y от -1 до 1. Все y совпали — расширяем на 1.
  if (!hasDrawable) {
    series.yMin = -1.0;
    series.yMax = 1.0;
  } else if (series.yMin == series.yMax) {
    series.yMin -= 1.0;
    series.yMax += 1.0;
  }
  return series;
}

// Координата SVG всегда с 6 знаками. Минус ноль печатается как 0.
inline std::string FormatCoordinate(double value) {
  if (value == 0.0) {
    value = 0.0;
  }
  std::ostringstream out;
  out.setf(std::ios::fixed);
  out.precision(6);
  out << value;
  return out.str();
}

// Подпись деления оси: целое без дроби, иначе два знака.
inline std::string FormatTick(double value) {
  if (value == 0.0) {
    value = 0.0;
  }
  const double shown = std::round(value * 100.0) / 100.0;
  const double nearest = std::round(shown);
  if (std::abs(shown - nearest) < 1e-8 && std::abs(nearest) <= 1e15) {
    return std::to_string(static_cast<long long>(nearest));
  }
  std::ostringstream out;
  out.setf(std::ios::fixed);
  out.precision(2);
  out << shown;
  return out.str();
}

// Точки подписей на отрезке. Шаг — 1, 2 или 5, умноженные на степень десяти.
inline std::vector<double> AxisTicks(double minValue, double maxValue) {
  std::vector<double> ticks;
  ticks.push_back(minValue);
  const double span = maxValue - minValue;
  if (span > 0.0 && std::isfinite(span)) {
    const double rough = span / 4.0;
    const double pow10 = std::pow(10.0, std::floor(std::log10(rough)));
    if (std::isfinite(pow10) && pow10 > 0.0) {
      const double mantissa = rough / pow10;
      double nice = 10.0;
      if (mantissa <= 1.0) {
        nice = 1.0;
      } else if (mantissa <= 2.0) {
        nice = 2.0;
      } else if (mantissa <= 5.0) {
        nice = 5.0;
      }
      const double step = nice * pow10;
      const double first = std::ceil(minValue / step - 1e-9) * step;
      for (int i = 0; i < 8; ++i) {
        const double value = first + static_cast<double>(i) * step;
        if (value >= maxValue - step * 1e-6) {
          break;
        }
        if (value > minValue + step * 0.25) {
          ticks.push_back(value);
        }
      }
    }
  }
  if (std::abs(ticks.back() - maxValue) > 1e-8) {
    ticks.push_back(maxValue);
  }
  return ticks;
}

// Добавляет в SVG одну линию заданного цвета.
inline void AppendLine(std::ostringstream& svg, double x1, double y1, double x2,
                       double y2, const char* color) {
  svg << "<line x1=\"" << FormatCoordinate(x1) << "\" y1=\"" << FormatCoordinate(y1)
      << "\" x2=\"" << FormatCoordinate(x2) << "\" y2=\"" << FormatCoordinate(y2)
      << "\" stroke=\"" << color << "\" stroke-width=\"1\"/>\n";
}

// Добавляет в SVG подпись деления. anchor задаёт выравнивание текста.
inline void AppendTickLabel(std::ostringstream& svg, double x, double y,
                            const char* anchor, const std::string& text) {
  svg << "<text x=\"" << FormatCoordinate(x) << "\" y=\"" << FormatCoordinate(y)
      << "\" font-size=\"11\" font-family=\"sans-serif\" fill=\"#222222\" text-anchor=\""
      << anchor << "\">" << text << "</text>\n";
}

// Рисует оси, деления и числа. Если ноль внутри диапазона, проводит линию через него.
inline void AppendAxes(std::ostringstream& svg, double a, double b, double yMin,
                       double yMax, int width, int height) {
  const double left = kPlotMargin;
  const double right = static_cast<double>(width - kPlotMargin);
  const double top = kPlotMargin;
  const double bottom = static_cast<double>(height - kPlotMargin);
  const auto mapX = [&](double x) {
    return left + (x - a) / (b - a) * (right - left);
  };
  const auto mapY = [&](double y) {
    return top + (yMax - y) / (yMax - yMin) * (bottom - top);
  };

  if (0.0 > a && 0.0 < b) {
    const double x0 = mapX(0.0);
    AppendLine(svg, x0, top, x0, bottom, "#bbbbbb");
  }
  if (0.0 > yMin && 0.0 < yMax) {
    const double y0 = mapY(0.0);
    AppendLine(svg, left, y0, right, y0, "#bbbbbb");
  }

  AppendLine(svg, left, bottom, right, bottom, "#444444");
  AppendLine(svg, left, top, left, bottom, "#444444");

  for (const double x : AxisTicks(a, b)) {
    const double px = mapX(x);
    AppendLine(svg, px, bottom, px, bottom - 4.0, "#444444");
    AppendTickLabel(svg, px, bottom + 14.0, "middle", FormatTick(x));
  }
  for (const double y : AxisTicks(yMin, yMax)) {
    const double py = mapY(y);
    AppendLine(svg, left, py, left + 4.0, py, "#444444");
    AppendTickLabel(svg, left - 6.0, py + 4.0, "end", FormatTick(y));
  }
}

// Собирает текст SVG: фон, оси и ломаные по непрерывным кускам годных точек.
inline std::string BuildPlotSvg(const PlotSeries& series, double a, double b,
                                int width, int height) {
  const double yMin = series.yMin;
  const double yMax = series.yMax;
  const auto mapX = [&](double x) {
    return kPlotMargin + (x - a) / (b - a) * (width - 2 * kPlotMargin);
  };
  const auto mapY = [&](double y) {
    return kPlotMargin + (yMax - y) / (yMax - yMin) * (height - 2 * kPlotMargin);
  };

  std::ostringstream svg;
  svg << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"" << width
      << "\" height=\"" << height << "\" viewBox=\"0 0 " << width << ' '
      << height << "\">\n";
  svg << "<rect x=\"0\" y=\"0\" width=\"" << width << "\" height=\"" << height
      << "\" fill=\"#ffffff\"/>\n";
  AppendAxes(svg, a, b, yMin, yMax, width, height);
  std::size_t runStart = 0;
  while (runStart < series.samples.size()) {
    while (runStart < series.samples.size() && !series.samples[runStart].drawable) {
      ++runStart;
    }
    std::size_t runEnd = runStart;
    while (runEnd < series.samples.size() && series.samples[runEnd].drawable) {
      ++runEnd;
    }
    // Одна точка — ещё не линия, её не рисуем.
    if (runEnd - runStart >= 2) {
      svg << "<polyline fill=\"none\" stroke=\"#000000\" stroke-width=\"1\" points=\"";
      for (std::size_t i = runStart; i < runEnd; ++i) {
        if (i > runStart) {
          svg << ' ';
        }
        svg << FormatCoordinate(mapX(series.samples[i].x)) << ','
            << FormatCoordinate(mapY(series.samples[i].y));
      }
      svg << "\"/>\n";
    }
    runStart = runEnd;
  }
  svg << "</svg>\n";
  return svg.str();
}

// Пишет текст в файл двоично, чтобы перевод строки остался LF.
inline void WritePlotFile(const std::string& path, const std::string& text) {
  std::ofstream out(path, std::ios::binary);
  if (!out) {
    ReportError("Не удалось записать график в файл " + path);
  }
  out.write(text.data(), static_cast<std::streamsize>(text.size()));
  out.close();
  if (!out) {
    ReportError("Не удалось записать график в файл " + path);
  }
}

}  // namespace detail

// Строит график функции на [a, b] и записывает SVG в path.
// threshold отсекает слишком большие значения, width и height — размер холста.
inline void PlotSvg(const TFunction& function, double a, double b,
                    int pointCount, const std::string& path,
                    double threshold = 1e6, int width = 640, int height = 480) {
  detail::RequirePlotArgs(a, b, pointCount, threshold, width, height);
  const detail::PlotSeries series =
      detail::SampleFunction(function, a, b, pointCount, threshold);
  detail::WritePlotFile(path, detail::BuildPlotSvg(series, a, b, width, height));
}

}  // namespace func
