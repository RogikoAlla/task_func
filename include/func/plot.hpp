#pragma once

#include "func/error.hpp"
#include "func/function.hpp"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace func {

inline constexpr int kPlotMargin = 40;

inline void PlotSvg(const TFunction& function, double a, double b,
                    int pointCount, const std::string& path,
                    double threshold = 1e6, int width = 640, int height = 480) {
  if (pointCount < 2) {
    ReportError("Число точек графика должно быть не меньше 2.");
  }
  if (!(a < b)) {
    ReportError("Левая граница отрезка должна быть меньше правой.");
  }
  if (threshold < 0.0) {
    ReportError("Порог разрыва графика не может быть отрицательным.");
  }
  if (width <= 2 * kPlotMargin || height <= 2 * kPlotMargin) {
    ReportError("Ширина и высота графика должны быть больше 80.");
  }

  struct Sample {
    double x;
    double y;
    bool drawable;
  };
  std::vector<Sample> samples;
  samples.reserve(static_cast<std::size_t>(pointCount));
  double yMin = 0.0;
  double yMax = 0.0;
  bool hasDrawable = false;
  for (int i = 0; i < pointCount; ++i) {
    const double x =
        a + (b - a) * static_cast<double>(i) / static_cast<double>(pointCount - 1);
    const double y = function(x);
    const bool drawable = std::isfinite(y) && std::abs(y) <= threshold;
    if (drawable) {
      if (!hasDrawable) {
        yMin = y;
        yMax = y;
        hasDrawable = true;
      } else {
        yMin = std::min(yMin, y);
        yMax = std::max(yMax, y);
      }
    }
    samples.push_back(Sample{x, y, drawable});
  }
  if (!hasDrawable) {
    yMin = -1.0;
    yMax = 1.0;
  } else if (yMin == yMax) {
    yMin -= 1.0;
    yMax += 1.0;
  }

  const auto format = [](double value) {
    if (value == 0.0) {
      value = 0.0;
    }
    std::ostringstream out;
    out.setf(std::ios::fixed);
    out.precision(6);
    out << value;
    return out.str();
  };
  const auto mapX = [&](double x) {
    return kPlotMargin + (x - a) / (b - a) * (width - 2 * kPlotMargin);
  };
  const auto mapY = [&](double y) {
    return kPlotMargin +
           (yMax - y) / (yMax - yMin) * (height - 2 * kPlotMargin);
  };

  std::ostringstream svg;
  svg << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"" << width
      << "\" height=\"" << height << "\" viewBox=\"0 0 " << width << ' '
      << height << "\">\n";
  svg << "<rect x=\"0\" y=\"0\" width=\"" << width << "\" height=\"" << height
      << "\" fill=\"#ffffff\"/>\n";
  std::size_t runStart = 0;
  while (runStart < samples.size()) {
    while (runStart < samples.size() && !samples[runStart].drawable) {
      ++runStart;
    }
    std::size_t runEnd = runStart;
    while (runEnd < samples.size() && samples[runEnd].drawable) {
      ++runEnd;
    }
    if (runEnd - runStart >= 2) {
      svg << "<polyline fill=\"none\" stroke=\"#000000\" stroke-width=\"1\" points=\"";
      for (std::size_t i = runStart; i < runEnd; ++i) {
        if (i > runStart) {
          svg << ' ';
        }
        svg << format(mapX(samples[i].x)) << ',' << format(mapY(samples[i].y));
      }
      svg << "\"/>\n";
    }
    runStart = runEnd;
  }
  svg << "</svg>\n";

  std::ofstream out(path, std::ios::binary);
  if (!out) {
    ReportError("Не удалось записать график в файл " + path);
  }
  const std::string text = svg.str();
  out.write(text.data(), static_cast<std::streamsize>(text.size()));
  if (!out) {
    ReportError("Не удалось записать график в файл " + path);
  }
}

}  // namespace func
