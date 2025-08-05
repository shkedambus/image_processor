#include "negative_filter.h"

void NegativeFilter::Process(Image& image) {
    const Pixels& pixels = image.GetPixels();
    Pixels new_pixels = pixels;

    for (auto& pixel_row : new_pixels) {
        for (auto& pixel : pixel_row) {
            u_int8_t new_red = std::clamp<u_int8_t>(255 - pixel.red, 0, 255);      // NOLINT
            u_int8_t new_green = std::clamp<u_int8_t>(255 - pixel.green, 0, 255);  // NOLINT
            u_int8_t new_blue = std::clamp<u_int8_t>(255 - pixel.blue, 0, 255);    // NOLINT

            pixel.red = new_red;
            pixel.green = new_green;
            pixel.blue = new_blue;
        }
    }
    image.SetPixels(new_pixels);
}
