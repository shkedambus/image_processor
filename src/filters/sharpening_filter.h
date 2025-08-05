#pragma once

#include "abstract_filter.h"

class SharpeningFilter : public AbstractFilter {
public:
    SharpeningFilter() = default;

    void Process(Image& image) override;
};
