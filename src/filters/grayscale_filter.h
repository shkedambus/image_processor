#pragma once

#include "abstract_filter.h"

class GrayscaleFilter : public AbstractFilter {
public:
    GrayscaleFilter() = default;

    void Process(Image& image) override;
};
