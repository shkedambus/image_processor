#include "edge_detection_filter.h"
#include "grayscale_filter.h"

EdgeDetectionFilter::EdgeDetectionFilter(double threshold) : threshold_(threshold) {
}

void EdgeDetectionFilter::Process(Image& image) {
    GrayscaleFilter grayscale_filter;
    grayscale_filter.Process(image);

    int32_t height = static_cast<int32_t>(image.GetHeight());
    int32_t width = static_cast<int32_t>(image.GetWidth());

    const Pixels& pixels = image.GetPixels();
    Pixels new_pixels = pixels;

    const int32_t kernel[3][3] = {{0, -1, 0}, {-1, 4, -1}, {0, -1, 0}};

    for (int32_t y = 0; y < height; ++y) {
        for (int32_t x = 0; x < width; ++x) {
            int32_t new_value = 0;

            for (int32_t dy = -1; dy <= 1; ++dy) {
                for (int32_t dx = -1; dx <= 1; ++dx) {

                    int32_t new_y = std::clamp(y + dy, 0, height - 1);
                    int32_t new_x = std::clamp(x + dx, 0, width - 1);

                    int32_t factor = kernel[dy + 1][dx + 1];
                    const Pixel& closest_pixel = pixels[new_y][new_x];

                    new_value += factor * static_cast<int32_t>(closest_pixel.red);
                }
            }
            new_value = static_cast<u_int8_t>(std::clamp(new_value, 0, 255));  // NOLINT

            u_int8_t new_color = (new_value > ColorToInt(threshold_)) ? 255 : 0;  // NOLINT
            new_pixels[y][x].red = new_color;
            new_pixels[y][x].green = new_color;
            new_pixels[y][x].blue = new_color;
        }
    }
    image.SetPixels(new_pixels);
}
