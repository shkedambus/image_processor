#include "crop_filter.h"

CropFilter::CropFilter(u_int32_t new_width, u_int32_t new_height) : new_width_(new_width), new_height_(new_height) {
}

void CropFilter::Process(Image& image) {
    const Pixels& pixels = image.GetPixels();
    Pixels new_pixels = pixels;

    u_int32_t width = std::min(new_width_, image.GetWidth());
    u_int32_t height = std::min(new_height_, image.GetHeight());

    new_pixels.resize(height);

    for (auto& pixel_row : new_pixels) {
        pixel_row.resize(width);
    }

    image.SetHeight(height);
    image.SetWidth(width);
    image.SetPixels(new_pixels);
}
