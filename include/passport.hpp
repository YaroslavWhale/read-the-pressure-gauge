#pragma once

#include <string>

namespace gauge {

struct Passport {
    double p_min = 0.0;
    double p_max = 10.0;
    double zero_deg = 135.0;
    double span_deg = 270.0;
    std::string unit = "kgf/cm2";
    std::string name = "ДМ02-100-1-М";
};

Passport passportByName(const std::string& name);

double angleToPressure(double angleDeg, const Passport& passport);

}  // namespace gauge
