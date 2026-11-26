#include "needle.hpp"

#include <algorithm>
#include <cmath>
#include <vector>

#include <opencv2/imgproc.hpp>

#include "geometry.hpp"

namespace gauge {

cv::Mat darkMask(const cv::Mat& gray) {

    cv::Mat mask;
    cv::threshold(gray, mask, 0.0, 255.0, cv::THRESH_BINARY_INV | cv::THRESH_OTSU);
    return mask;
}

double findNeedleAngle(const cv::Mat& mask, const cv::Point2f& center, float radius) {
    const int steps = 720;
    std::vector<double> score(steps, 0.0);
    double best = -1.0;

    for (int i = 0; i < steps; ++i) {
        const double angleDeg = i * 360.0 / steps;
        int dark = 0;
        for (double r = 0.20 * radius; r <= 0.85 * radius; r += 2.0) {
            const cv::Point2f p = pointOnRay(center, r, angleDeg);
            const int x = static_cast<int>(std::lround(p.x));
            const int y = static_cast<int>(std::lround(p.y));
            if (x < 0 || y < 0 || x >= mask.cols || y >= mask.rows) continue;
            if (mask.at<unsigned char>(y, x) != 0) ++dark;
        }
        score[i] = dark;
        best = std::max(best, score[i]);
    }

    double sumX = 0.0, sumY = 0.0;
    for (int i = 0; i < steps; ++i) {
        if (score[i] < 0.9 * best) continue;
        const double rad = i * 360.0 / steps * CV_PI / 180.0;
        sumX += score[i] * std::cos(rad);
        sumY += score[i] * std::sin(rad);
    }
    return normalizeDeg(std::atan2(sumY, sumX) * 180.0 / CV_PI);
}

}  // namespace gauge
