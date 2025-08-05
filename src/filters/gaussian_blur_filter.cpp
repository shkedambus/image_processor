#include "gaussian_blur_filter.h"
#include <cmath>

GaussianBlurFilter::GaussianBlurFilter(double sigma) : sigma_(sigma) {
}

void GaussianBlurFilter::Process(Image& image) {
    int kernel_radius = static_cast<int>(std::ceil(3 * sigma_));
    int kernel_size = 2 * kernel_radius + 1;
    std::vector<double> kernel = CreateGaussianKernel(kernel_size, sigma_);

    Pixels blurred_pixels = ApplySeparableGaussianBlur(image.GetPixels(), kernel, kernel_radius);
    image.SetPixels(blurred_pixels);
}

std::vector<double> GaussianBlurFilter::CreateGaussianKernel(int kernel_size, double sigma) {
    std::vector<double> kernel(kernel_size);
    double sigma2 = sigma * sigma;
    double normalization_factor = 1 / (sqrt(2 * M_PI) * sigma);

    int radius = kernel_size / 2;
    double sum = 0.0;

    for (int i = 0; i < kernel_size; ++i) {
        double x = i - radius;
        kernel[i] = normalization_factor * exp(-(x * x) / (2 * sigma2));
        sum += kernel[i];
    }

    for (double& value : kernel) {
        value /= sum;
    }

    return kernel;
}

Pixels GaussianBlurFilter::ApplySeparableGaussianBlur(const Pixels& pixels, const std::vector<double>& kernel,
                                                      int kernel_radius) {
    int width = static_cast<int>(pixels[0].size());
    int height = static_cast<int>(pixels.size());
    Pixels temp_pixels = pixels;
    Pixels blurred_pixels = pixels;

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            double new_red = 0.0;
            double new_green = 0.0;
            double new_blue = 0.0;

            for (int i = -kernel_radius; i <= kernel_radius; ++i) {
                int xi = std::clamp(x + i, 0, width - 1);

                new_red += pixels[y][xi].red * kernel[kernel_radius + i];
                new_green += pixels[y][xi].green * kernel[kernel_radius + i];
                new_blue += pixels[y][xi].blue * kernel[kernel_radius + i];
            }

            temp_pixels[y][x].red = static_cast<u_int8_t>(new_red);
            temp_pixels[y][x].green = static_cast<u_int8_t>(new_green);
            temp_pixels[y][x].blue = static_cast<u_int8_t>(new_blue);
        }
    }

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            double new_red = 0.0;
            double new_green = 0.0;
            double new_blue = 0.0;

            for (int i = -kernel_radius; i <= kernel_radius; ++i) {
                int yi = std::clamp(y + i, 0, height - 1);

                new_red += temp_pixels[yi][x].red * kernel[kernel_radius + i];
                new_green += temp_pixels[yi][x].green * kernel[kernel_radius + i];
                new_blue += temp_pixels[yi][x].blue * kernel[kernel_radius + i];
            }

            blurred_pixels[y][x].red = static_cast<u_int8_t>(new_red);
            blurred_pixels[y][x].green = static_cast<u_int8_t>(new_green);
            blurred_pixels[y][x].blue = static_cast<u_int8_t>(new_blue);
        }
    }
    return blurred_pixels;
}
