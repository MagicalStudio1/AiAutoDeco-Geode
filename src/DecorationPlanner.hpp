#pragma once

#include <cstddef>
#include <vector>

namespace autodeco {
    struct Point {
        float x;
        float y;
    };

    std::vector<Point> buildPlan(const std::vector<Point>& anchors, std::size_t limit = 24);
}
