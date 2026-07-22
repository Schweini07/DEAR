#pragma once

#include <string>
#include <cstdint>
#include <vector>

// using https://dev.to/muiz6/c-how-to-write-a-bitmap-image-from-scratch-1k6m

struct Header
    {
        const uint16_t identifier = 0x4D42;
        uint32_t length;
        uint32_t reserved_bytes = 0;
        uint32_t data_offset = 122;

        void SaveToFile(std::ofstream &file);
    };

    struct InfoHeader
    {
        uint32_t header_length = 108;
        uint32_t width;
        uint32_t height;
        uint16_t number_of_color_planes = 1;
        uint16_t color_depth = 32;
        uint32_t compression_format = 3;
        uint32_t raw_data_size;
        uint32_t horizontal_resolution = 0;
        uint32_t vertical_resolution = 0;
        uint32_t color_table_entries = 0;
        uint32_t important_colors = 0;

        uint32_t red_mask = 0x00FF0000;
        uint32_t green_mask = 0x0000FF00;
        uint32_t blue_mask = 0x000000FF;
        uint32_t alpha_mask = 0xFF000000;
        uint32_t color_space_type = 0x73524742;
        uint8_t color_endpoints[36] = {0};
        uint32_t gamma_red = 0;
        uint32_t gamma_green = 0;
        uint32_t gamma_blue = 0;

        void SaveToFile(std::ofstream &file);
    };

    struct Pixel
    {
        uint8_t blue;
        uint8_t green;
        uint8_t red;
        uint8_t alpha;

        void SaveToFile(std::ofstream &file);
    };

class BitMap
{
public:
    BitMap();
    ~BitMap() = default;

    void Save(const std::vector<uint8_t> &data, uint32_t width, uint32_t height, std::string file_path);
};
