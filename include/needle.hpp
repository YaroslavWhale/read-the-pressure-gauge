#pragma once

#include <opencv2/core.hpp>

namespace gauge {

cv::Mat darkMask(const cv::Mat& gray);

double findNeedleAngle(const cv::Mat& mask, const cv::Point2f& center, float radius);

}  // namespace gauge
