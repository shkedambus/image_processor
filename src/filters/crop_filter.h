#pragma once

#include "abstract_filter.h"
#include <iostream>

class CropFilter : public AbstractFilter {
private:
    u_int32_t new_width_;
    u_int32_t new_height_;

public:
    CropFilter(u_int32_t new_width, u_int32_t new_height);

    void Process(Image& image) override;
};
