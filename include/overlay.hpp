#pragma once

#include <opencv2/core.hpp>

#include "dial.hpp"
#include "passport.hpp"

namespace gauge {

cv::Mat drawResult(const cv::Mat& image, const Dial& dial, double angleDeg, double pressure,
                   const Passport& passport);

}  // namespace gauge
