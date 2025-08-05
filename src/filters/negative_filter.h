#pragma once

#include "abstract_filter.h"

class NegativeFilter : public AbstractFilter {
public:
    NegativeFilter() = default;

    void Process(Image& image) override;
};
