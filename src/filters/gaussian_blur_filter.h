#pragma once

#include "abstract_filter.h"

class GaussianBlurFilter : public AbstractFilter {
private:
    double sigma_;

    std::vector<double> CreateGaussianKernel(int kernel_size, double sigma);

    Pixels ApplySeparableGaussianBlur(const Pixels& pixels, const std::vector<double>& kernel, int kernel_radius);

public:
    explicit GaussianBlurFilter(double sigma);

    void Process(Image& image) override;
};
