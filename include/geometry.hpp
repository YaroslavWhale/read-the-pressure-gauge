#pragma once

#include <opencv2/core.hpp>

namespace gauge {

double normalizeDeg(double deg);

cv::Point2f pointOnRay(const cv::Point2f& center, double radius, double angleDeg);

}  // namespace gauge
