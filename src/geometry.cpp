#include "geometry.hpp"

#include <cmath>

namespace gauge {

double normalizeDeg(double deg) {
    deg = std::fmod(deg, 360.0);
    if (deg < 0.0) deg += 360.0;
    return deg;
}

cv::Point2f pointOnRay(const cv::Point2f& center, double radius, double angleDeg) {
    const double rad = angleDeg * CV_PI / 180.0;
    return cv::Point2f(static_cast<float>(center.x + radius * std::cos(rad)),
                       static_cast<float>(center.y + radius * std::sin(rad)));
}

}  // namespace gauge
