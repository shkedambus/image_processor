#include "src/image.h"
#include "src/filters/crop_filter.h"
#include "src/filters/edge_detection_filter.h"
#include "src/filters/gaussian_blur_filter.h"
#include "src/filters/grayscale_filter.h"
#include "src/filters/negative_filter.h"
#include "src/filters/sharpening_filter.h"
#include <cstdlib>
#include <functional>
#include <map>
#include <string>

enum class EFilterType { Crop, Grayscale, Negative, Sharpening, EdgeDetection, GaussianBlur };

struct Params {
    EFilterType filter;
    std::vector<size_t> args;
};

std::vector<Params> ParseCommandLineArguments(int argc, char** argv) {
    std::vector<Params> params;
    std::map<std::string, std::pair<EFilterType, int>> filters_map = {
        {"-crop", {EFilterType::Crop, 2}},          {"-gs", {EFilterType::Grayscale, 0}},
        {"-neg", {EFilterType::Negative, 0}},       {"-sharp", {EFilterType::Sharpening, 0}},
        {"-edge", {EFilterType::EdgeDetection, 1}}, {"-blur", {EFilterType::GaussianBlur, 1}}};

    for (int i = 3; i < argc;) {
        std::string filter = argv[i];
        auto it = filters_map.find(filter);
        if (it != filters_map.end()) {
            Params param;
            param.filter = it->second.first;
            int expected_args = it->second.second;
            for (int j = 1; j <= expected_args; ++j) {
                if (i + j < argc) {
                    param.args.emplace_back(std::atol(argv[i + j]));
                } else {
                    std::cerr << "Invalid arguments for " << filter << std::endl;
                    break;
                }
            }
            params.push_back(param);
            i += expected_args + 1;
        } else {
            std::cerr << "Invalid filter: " << filter << std::endl;
            ++i;
        }
    }

    return params;
}

void ApplyFilters(const std::vector<Params>& params, Image& image) {
    for (const auto& param : params) {
        switch (param.filter) {
            case EFilterType::Crop: {
                CropFilter crop_filter(param.args[0], param.args[1]);
                crop_filter.Process(image);
            } break;
            case EFilterType::Grayscale: {
                GrayscaleFilter grayscale_filter;
                grayscale_filter.Process(image);
            } break;
            case EFilterType::Negative: {
                NegativeFilter negative_filter;
                negative_filter.Process(image);
            } break;
            case EFilterType::Sharpening: {
                SharpeningFilter sharpening_filter;
                sharpening_filter.Process(image);
            } break;
            case EFilterType::EdgeDetection: {
                EdgeDetectionFilter edge_detection_filter(static_cast<double>(param.args[0]));
                edge_detection_filter.Process(image);
            } break;
            case EFilterType::GaussianBlur: {
                GaussianBlurFilter gaussian_blur_filter(static_cast<double>(param.args[0]));
                gaussian_blur_filter.Process(image);
            } break;
            default:
                break;
        }
    }
}

int main(int argc, char** argv) {
    if (argc < 3) {
        std::cerr << "Not enough arguments." << std::endl;
        return HundredTwentySeven;
    }

    std::string input_file = argv[1];
    std::string output_file = argv[2];

    std::vector<Params> params = ParseCommandLineArguments(argc, argv);

    Image image;

    image.ReadBMP(input_file);

    ApplyFilters(params, image);

    // CropFilter crop_filter(999, 1999);
    // crop_filter.Process(image);

    // GrayscaleFilter grayscale_filter;
    // grayscale_filter.Process(image);

    // NegativeFilter negative_filter;
    // negative_filter.Process(image);

    // SharpeningFilter sharpening_filter;
    // sharpening_filter.Process(image);

    // EdgeDetectionFilter edge_detection_filter(1);
    // edge_detection_filter.Process(image);

    image.WriteBMP(output_file);

    return 0;
}
