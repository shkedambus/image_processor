#pragma once

#include "abstract_filter.h"

class EdgeDetectionFilter : AbstractFilter {
private:
    double threshold_;

public:
    explicit EdgeDetectionFilter(double threshold);

    void Process(Image& image) override;
};
