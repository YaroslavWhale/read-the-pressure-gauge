#include "passport.hpp"

#include "geometry.hpp"

namespace gauge {

Passport passportByName(const std::string& name) {
    Passport p;
    if (name == "km2") {
        p.name = "КМ2 (РОСМА)";
        p.unit = "kPa";
    }
    return p;
}

double angleToPressure(double angleDeg, const Passport& passport) {
    double passed = normalizeDeg(angleDeg - passport.zero_deg);

    if (passport.span_deg > 0.0) {
        if (passed > 360.0 - 30.0) passed -= 360.0;
    } else {
        if (passed > 0.0) passed -= 360.0;
        if (passed < -330.0) passed = 0.0;
    }

    const double fraction = passed / passport.span_deg;
    return passport.p_min + fraction * (passport.p_max - passport.p_min);
}

}  // namespace gauge
