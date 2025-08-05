#pragma once

#include "constants.h"
#include <algorithm>
#include <iostream>
#include <fstream>
#include <vector>

#pragma pack(push, 1)

struct BMPHeader {
    u_int16_t file_type{FileType};
    u_int32_t size{0};
    u_int32_t reserved{0};
    u_int32_t offset{0};
};

struct DIBHeader {
    u_int32_t size{0};
    u_int32_t width{0};
    u_int32_t height{0};
    u_int16_t planes{1};
    u_int16_t bits_per_pixel{0};
    u_int32_t compression{0};
    u_int32_t image_size{0};
    int32_t x_pixels_per_meter{0};
    int32_t y_pixels_per_meter{0};
    u_int32_t colours_used{0};
    u_int32_t important_colours{0};
};

#pragma pack(pop)

struct Pixel {
    u_int8_t blue;
    u_int8_t green;
    u_int8_t red;
};

using Pixels = std::vector<std::vector<Pixel>>;

class Image {
private:
    Pixels pixels_;
    BMPHeader file_header_;
    DIBHeader dib_header_;

public:
    Image();

    Image(Pixels pixels, BMPHeader file_header, DIBHeader dib_header);

    u_int32_t GetWidth() const;

    u_int32_t GetHeight() const;

    const Pixels& GetPixels() const;

    void SetWidth(u_int32_t new_width);

    void SetHeight(u_int32_t new_height);

    void SetPixels(const Pixels& new_pixels);

    void ReadBMP(const std::string& filename);

    void WriteBMP(const std::string& filename);
};
