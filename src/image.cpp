#include "image.h"

Image::Image() {
    file_header_ = BMPHeader();
    dib_header_ = DIBHeader();
    pixels_ = Pixels();
}

Image::Image(Pixels pixels, BMPHeader file_header, DIBHeader dib_header)
    : pixels_(pixels), file_header_(file_header), dib_header_(dib_header) {
}

u_int32_t Image::GetWidth() const {
    return dib_header_.width;
}

u_int32_t Image::GetHeight() const {
    return dib_header_.height;
}

const Pixels& Image::GetPixels() const {
    return pixels_;
}

void Image::SetWidth(u_int32_t new_width) {
    dib_header_.width = std::min(GetWidth(), new_width);
}

void Image::SetHeight(u_int32_t new_height) {
    dib_header_.height = std::min(GetHeight(), new_height);
}

void Image::SetPixels(const Pixels& new_pixels) {
    if (new_pixels.size() == GetHeight() && !new_pixels.empty() && new_pixels[0].size() == GetWidth()) {
        pixels_ = new_pixels;
    } else {
        std::cerr << "Error: invalid width and height in SetPixels." << std::endl;
    }
}

void Image::ReadBMP(const std::string& filename) {
    std::ifstream input(filename, std::ios::in | std::ios::binary);
    if (!input) {
        std::cerr << "Cannot open the file." << std::endl;
        return;
    }

    input.read(reinterpret_cast<char*>(&file_header_), sizeof(file_header_));
    input.read(reinterpret_cast<char*>(&dib_header_), sizeof(dib_header_));

    if (file_header_.file_type != FileType) {
        std::cerr << "Error: Not a BMP file." << std::endl;
        return;
    }

    SetWidth(dib_header_.width);
    SetHeight(dib_header_.height);

    pixels_.resize(GetHeight(), std::vector<Pixel>(GetWidth()));
    int padding = (4 - (static_cast<int>(GetWidth() * sizeof(Pixel)) % 4)) % 4;

    input.seekg(file_header_.offset, input.beg);

    for (int32_t y = static_cast<int32_t>(GetHeight() - 1); y >= 0; y--) {
        for (auto& pixel : pixels_[y]) {
            input.read(reinterpret_cast<char*>(&pixel), sizeof(Pixel));
        }
        input.ignore(padding);
    }
    input.close();
}

void Image::WriteBMP(const std::string& filename) {
    std::ofstream output(filename, std::ios::out | std::ios::binary);
    if (!output) {
        std::cerr << "Cannot open the file." << std::endl;
        return;
    }

    file_header_.size = sizeof(BMPHeader) + sizeof(DIBHeader) + (GetWidth() * GetHeight() * sizeof(Pixel));
    file_header_.offset = sizeof(BMPHeader) + sizeof(DIBHeader);

    output.write(reinterpret_cast<char*>(&file_header_), sizeof(file_header_));
    output.write(reinterpret_cast<char*>(&dib_header_), sizeof(dib_header_));

    int padding = (4 - (static_cast<int>(GetWidth() * sizeof(Pixel)) % 4)) % 4;
    for (int32_t y = static_cast<int32_t>(GetHeight() - 1); y >= 0; --y) {
        for (const auto& pixel : pixels_[y]) {
            output.write(reinterpret_cast<const char*>(&pixel), sizeof(Pixel));
        }
        output.write("\0\0\0", padding);
    }
    output.close();
}
