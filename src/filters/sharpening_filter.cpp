#include "sharpening_filter.h"

void SharpeningFilter::Process(Image& image) {
    int32_t height = static_cast<int32_t>(image.GetHeight());
    int32_t width = static_cast<int32_t>(image.GetWidth());

    const Pixels& pixels = image.GetPixels();
    Pixels new_pixels = pixels;

    const int32_t kernel[3][3] = {{0, -1, 0}, {-1, 5, -1}, {0, -1, 0}};

    for (int32_t y = 0; y < height; ++y) {
        for (int32_t x = 0; x < width; ++x) {
            int32_t new_red = 0;
            int32_t new_green = 0;
            int32_t new_blue = 0;

            for (int32_t dy = -1; dy <= 1; ++dy) {
                for (int32_t dx = -1; dx <= 1; ++dx) {

                    int32_t new_y = std::clamp(y + dy, 0, height - 1);
                    int32_t new_x = std::clamp(x + dx, 0, width - 1);

                    int32_t factor = kernel[dy + 1][dx + 1];
                    const Pixel& closest_pixel = pixels[new_y][new_x];

                    new_red += factor * static_cast<int32_t>(closest_pixel.red);
                    new_green += factor * static_cast<int32_t>(closest_pixel.green);
                    new_blue += factor * static_cast<int32_t>(closest_pixel.blue);
                }
            }
            new_red = std::clamp(new_red, 0, 255);      // NOLINT
            new_green = std::clamp(new_green, 0, 255);  // NOLINT
            new_blue = std::clamp(new_blue, 0, 255);    // NOLINT

            new_pixels[y][x].red = static_cast<u_int8_t>(new_red);
            new_pixels[y][x].green = static_cast<u_int8_t>(new_green);
            new_pixels[y][x].blue = static_cast<u_int8_t>(new_blue);
        }
    }
    image.SetPixels(new_pixels);
}
