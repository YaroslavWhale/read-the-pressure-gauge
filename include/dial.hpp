#pragma once

#include <opencv2/core.hpp>

namespace gauge {

struct Dial {
    cv::Point2f center{0.f, 0.f};
    float radius = 0.f;
    bool found() const { return radius > 0.f; }
};

Dial findDial(const cv::Mat& gray);

}  // namespace gauge
