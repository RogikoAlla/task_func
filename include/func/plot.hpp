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

inline constexpr int kPlotMargin = 40;

struct PlotSample {
  double x;
  double y;
  bool drawable;
};

struct PlotSeries {
  std::vector<PlotSample> samples;
  double yMin;
  double yMax;
};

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
  if (!hasDrawable) {
    series.yMin = -1.0;
    series.yMax = 1.0;
  } else if (series.yMin == series.yMax) {
    series.yMin -= 1.0;
    series.yMax += 1.0;
  }
  return series;
}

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
  std::size_t runStart = 0;
  while (runStart < series.samples.size()) {
    while (runStart < series.samples.size() && !series.samples[runStart].drawable) {
      ++runStart;
    }
    std::size_t runEnd = runStart;
    while (runEnd < series.samples.size() && series.samples[runEnd].drawable) {
      ++runEnd;
    }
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

inline void PlotSvg(const TFunction& function, double a, double b,
                    int pointCount, const std::string& path,
                    double threshold = 1e6, int width = 640, int height = 480) {
  detail::RequirePlotArgs(a, b, pointCount, threshold, width, height);
  const detail::PlotSeries series =
      detail::SampleFunction(function, a, b, pointCount, threshold);
  detail::WritePlotFile(path, detail::BuildPlotSvg(series, a, b, width, height));
}

}  // namespace func
