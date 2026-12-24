#include "DecorationPlanner.hpp"

#include <array>
#include <cmath>

namespace autodeco {
    std::vector<Point> buildPlan(const std::vector<Point>& anchors, std::size_t limit) {
        constexpr float offset = 24.f;
        constexpr float minimumSpacing = 18.f;
        constexpr std::array<Point, 4> offsets{{
            {-offset, offset},
            {offset, offset},
            {-offset, -offset},
            {offset, -offset},
        }};

        std::vector<Point> plan;
        plan.reserve(limit);

        for (auto const& anchor : anchors) {
            for (auto const& delta : offsets) {
                if (plan.size() >= limit) {
                    return plan;
                }

                Point candidate{anchor.x + delta.x, anchor.y + delta.y};
                bool tooClose = false;
                for (auto const& placed : plan) {
                    auto dx = candidate.x - placed.x;
                    auto dy = candidate.y - placed.y;
                    if (std::hypot(dx, dy) < minimumSpacing) {
                        tooClose = true;
                        break;
                    }
                }

                if (!tooClose) {
                    plan.push_back(candidate);
                }
            }
        }

        return plan;
    }
}
