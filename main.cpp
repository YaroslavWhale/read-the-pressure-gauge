#include <cstdio>
#include <string>

#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>

#include "dial.hpp"
#include "needle.hpp"
#include "overlay.hpp"
#include "passport.hpp"

int main(int argc, char** argv) {
    const std::string imagePath = argv[1];
    const gauge::Passport passport = gauge::passportByName(argc > 2 ? argv[2] : "dm02");

    const cv::Mat image = cv::imread(imagePath, cv::IMREAD_COLOR);
    if (image.empty()) {
        std::fprintf(stderr, "Не удалось открыть файл: %s\n", imagePath.c_str());
        return 1;
    }
    cv::Mat gray;
    cv::cvtColor(image, gray, cv::COLOR_BGR2GRAY);

    const gauge::Dial dial = gauge::findDial(gray);
    if (!dial.found()) {
        std::printf("Циферблат не найден.\n");
        return 3;
    }

    const cv::Mat mask = gauge::darkMask(gray);
    const double angleDeg = gauge::findNeedleAngle(mask, dial.center, dial.radius);

    const double pressure = gauge::angleToPressure(angleDeg, passport);

    std::printf("Прибор:     %s (%s)\n", passport.name.c_str(), passport.unit.c_str());
    std::printf("Циферблат:  центр (%.0f, %.0f), радиус %.0f px\n", dial.center.x, dial.center.y,
                dial.radius);
    std::printf("Стрелка:    %.2f градусов\n", angleDeg);
    std::printf("Давление:   %.3f %s\n", pressure, passport.unit.c_str());

    if (argc > 3) {
        if (cv::imwrite(argv[3], gauge::drawResult(image, dial, angleDeg, pressure, passport))) {
            std::printf("Картинка с результатом сохранена: %s\n", argv[3]);
        } else {
            std::fprintf(stderr, "Не удалось записать %s\n", argv[3]);
        }
    }
    return 0;
}