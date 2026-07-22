#include "ETC1Converter.hpp"

#include <cstring>
#include <iostream>
#include <rg-etc1/rg_etc1.h>
#include <fstream>

ETC1Converter::ETC1Converter()
{
}

void ETC1Converter::Decode(std::vector<uint8_t> &compressed_data, std::vector<uint8_t> &decompressed_data, uint16_t width, uint16_t height, bool alpha)
{
    decompressed_data.resize(width * height * 4);

    uint32_t offset = 0;

    const uint8_t XT[4] = { 0, 4, 0, 4 };
    const uint8_t YT[4] = { 0, 0, 4, 4 };

    for (uint16_t y = 0; y < height; y += 8)
    {
        for (uint16_t x = 0; x < width; x += 8)
        {
            for (int t = 0; t < 4; t++)
            {
                uint64_t alpha_block = 0;

                if (alpha) 
                {
                    for (int i = 0; i < 8; i++) 
                    {
                        alpha_block |= static_cast<uint64_t>(compressed_data[offset + i]) << (i * 8);
                    }

                    offset += 8;
                }

                uint8_t decoded_block[64];
                uint8_t encoded_block[8];
                
                for (int i = 7; i >= 0; i--)
                    encoded_block[i] = compressed_data[(offset + 7) - i];

                bool success = rg_etc1::unpack_etc1_block(
                    encoded_block,
                    reinterpret_cast<uint32_t *>(decoded_block),
                    false
                );

                if (!success)
                    std::cerr << "Wasn't able to unpack ETC1 block at offset " << offset << "!\n";
            
                for (uint32_t decoded_block_y = 0; decoded_block_y < 4; decoded_block_y++)
                {
                    for (uint32_t decoded_block_x = 0; decoded_block_x < 4; decoded_block_x++)
                    {
                        uint32_t global_y = y + YT[t] + decoded_block_y;
                        uint32_t global_x = x + XT[t] + decoded_block_x;
                
                        if (global_x >= width || global_y >= height) 
                            continue;
                
                        uint32_t pixel_dest_start = (global_y * width * 4) + (global_x * 4);
                        uint32_t pixel_src_start = decoded_block_y * 16 + decoded_block_x * 4;

                        decompressed_data[pixel_dest_start + 0] = decoded_block[pixel_src_start + 0];
                        decompressed_data[pixel_dest_start + 1] = decoded_block[pixel_src_start + 1];
                        decompressed_data[pixel_dest_start + 2] = decoded_block[pixel_src_start + 2];
                
                        if (alpha)
                        {
                            int alpha_shift = (decoded_block_x * 4 + decoded_block_y) * 4;
                            
                            uint8_t a4 = (alpha_block >> alpha_shift) & 0xF;
                            decompressed_data[pixel_dest_start + 3] = (a4 << 4) | a4;
                        }
                        else
                        {
                            decompressed_data[pixel_dest_start + 3] = 255;
                        }
                    }
                }
                
                offset += 8; 
            }
        }
    }
}
