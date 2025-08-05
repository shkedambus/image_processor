#pragma once

#include "../image.h"
#include <algorithm>

class AbstractFilter {
public:
    virtual ~AbstractFilter() = default;

    virtual void Process(Image&) = 0;

    static double ColorToDouble(u_int8_t color) {
        return std::clamp(static_cast<double>(color) / 255.0, 0.0, 1.0);  // NOLINT
    }

    static u_int8_t ColorToInt(double color) {
        return static_cast<u_int8_t>(std::clamp(color, 0.0, 1.0) * 255.0);  // NOLINT
    }
};
