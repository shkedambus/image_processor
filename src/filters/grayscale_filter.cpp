#include "grayscale_filter.h"

void GrayscaleFilter::Process(Image& image) {
    const Pixels& pixels = image.GetPixels();
    Pixels new_pixels = pixels;

    for (auto& pixel_row : new_pixels) {
        for (auto& pixel : pixel_row) {
            double red_d = ColorToDouble(pixel.red);
            double green_d = ColorToDouble(pixel.green);
            double blue_d = ColorToDouble(pixel.blue);

            double gray_d = RedToGrayCoeff * red_d + GreenToGrayCoeff * green_d + BlueToGrayCoeff * blue_d;

            u_int8_t gray = ColorToInt(gray_d);

            pixel.red = gray;
            pixel.green = gray;
            pixel.blue = gray;
        }
    }
    image.SetPixels(new_pixels);
}
