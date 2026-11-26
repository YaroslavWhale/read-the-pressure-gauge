#include "overlay.hpp"

#include <cstdio>

#include <opencv2/imgproc.hpp>

#include "geometry.hpp"

namespace gauge {

cv::Mat drawResult(const cv::Mat& image, const Dial& dial, double angleDeg, double pressure,
                   const Passport& passport) {
    cv::Mat out = image.clone();
    if (out.channels() == 1) cv::cvtColor(out, out, cv::COLOR_GRAY2BGR);

    cv::circle(out, dial.center, static_cast<int>(std::lround(dial.radius)), cv::Scalar(0, 220, 0),
               2, cv::LINE_AA);

    const cv::Point2f tip = pointOnRay(dial.center, 0.85 * dial.radius, angleDeg);
    cv::line(out, dial.center, tip, cv::Scalar(0, 0, 255), 2, cv::LINE_AA);

    char text[160];
    std::snprintf(text, sizeof(text), "p = %.3f %s   (needle %.2f deg)", pressure,
                  passport.unit.c_str(), angleDeg);
    const cv::Point at(12, 36);
    cv::putText(out, text, at, cv::FONT_HERSHEY_SIMPLEX, 0.8, cv::Scalar(0, 0, 0), 2, cv::LINE_AA);
    cv::putText(out, text, at, cv::FONT_HERSHEY_SIMPLEX, 0.8, cv::Scalar(255, 255, 255), 1,
                cv::LINE_AA);
    return out;
}

}  // namespace gauge
