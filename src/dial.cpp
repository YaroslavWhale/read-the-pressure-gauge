#include "dial.hpp"

#include <algorithm>
#include <cmath>
#include <vector>

#include <opencv2/imgproc.hpp>

namespace gauge {

Dial findDial(const cv::Mat& gray) {
    cv::Mat blurred;
    cv::GaussianBlur(gray, blurred, cv::Size(5, 5), 0.0);

    const int minSide = std::min(gray.cols, gray.rows);
    const int minRadius = static_cast<int>(std::lround(0.25 * minSide));
    const int maxRadius = static_cast<int>(std::lround(0.55 * minSide));

    std::vector<cv::Vec3f> circles;
    cv::HoughCircles(blurred, circles, cv::HOUGH_GRADIENT,
                     /*dp=*/1.2,
                     /*minDist=*/minSide / 4.0,
                     /*param1=*/150.0,
                     /*param2=*/60.0,
                     minRadius, maxRadius);

    Dial largestAny;
    Dial largestInside;
    for (const cv::Vec3f& c : circles) {
        const Dial candidate{cv::Point2f(c[0], c[1]), c[2]};
        if (candidate.radius > largestAny.radius) largestAny = candidate;


        const bool inside = candidate.center.x - candidate.radius >= 0 &&
                            candidate.center.y - candidate.radius >= 0 &&
                            candidate.center.x + candidate.radius < gray.cols &&
                            candidate.center.y + candidate.radius < gray.rows;
        if (inside && candidate.radius > largestInside.radius) largestInside = candidate;
    }
    return largestInside.found() ? largestInside : largestAny;
}

}  // namespace gauge
