cmake_minimum_required(VERSION 3.22.1)

project(image_processor)

set(CMAKE_CXX_STANDARD 20)

add_executable(
        image_processor
        image_processor.cpp
        src/constants.h
        src/image.h
        src/image.cpp
        src/filters/abstract_filter.h
        src/filters/negative_filter.h
        src/filters/negative_filter.cpp
        src/filters/grayscale_filter.h
        src/filters/grayscale_filter.cpp
        src/filters/sharpening_filter.h
        src/filters/sharpening_filter.cpp
        src/filters/edge_detection_filter.h
        src/filters/edge_detection_filter.cpp
        src/filters/crop_filter.h
        src/filters/crop_filter.cpp
        src/filters/gaussian_blur_filter.h
        src/filters/gaussian_blur_filter.cpp
)
