#pragma once

#include <array>
#include <cstddef>

namespace autodeco {
    struct StylePreset {
        char const* name;
        unsigned char red;
        unsigned char green;
        unsigned char blue;
    };

    inline constexpr std::array<StylePreset, 20> kStyles{{
        {"Ocean", 34, 218, 255},
        {"Sakura", 255, 112, 194},
        {"Retro", 255, 206, 45},
        {"Cyberpunk", 190, 73, 255},
        {"Hell", 255, 75, 42},
        {"Space", 118, 87, 255},
        {"Nature", 108, 232, 71},
        {"Ice", 115, 220, 255},
        {"Minimalist", 232, 238, 246},
        {"Extreme Glow", 255, 47, 220},
        {"Ancient", 213, 157, 82},
        {"Technology", 27, 222, 244},
        {"Heaven", 255, 224, 135},
        {"Volcano", 255, 111, 28},
        {"Abstract", 255, 80, 192},
        {"Industrial", 255, 156, 52},
        {"Vaporwave", 255, 70, 225},
        {"Deep Ocean", 34, 107, 231},
        {"Fantasy", 194, 114, 255},
        {"Monochrome", 235, 241, 255},
    }};

    inline std::size_t nextStyle(std::size_t current) {
        return (current + 1) % kStyles.size();
    }
}
