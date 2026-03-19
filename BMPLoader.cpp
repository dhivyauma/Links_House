#include "BMPLoader.h"
#include <fstream>
#include <iostream>
#include <cstring>

unsigned char* loadARGB_BMP(const std::string& filename, int& width, int& height) {
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Cannot open BMP: " << filename << std::endl;
        return nullptr;
    }

    unsigned char header[54];
    file.read((char*)header, 54);

    // BMP signature check
    if (header[0] != 'B' || header[1] != 'M') {
        std::cerr << "Not a BMP file: " << filename << std::endl;
        return nullptr;
    }

    int dataOffset = *(int*)&header[10];
    width  = *(int*)&header[18];
    height = *(int*)&header[22];
    short bpp = *(short*)&header[28];

    // Seek to pixel data
    file.seekg(dataOffset, std::ios::beg);

    int rowSize = ((width * (bpp / 8)) + 3) & ~3; // 4-byte aligned rows
    int channels = bpp / 8;

    unsigned char* bmpData = new unsigned char[rowSize * abs(height)];
    file.read((char*)bmpData, rowSize * abs(height));

    // Convert to RGBA (BMP is BGR, bottom-up)
    unsigned char* rgba = new unsigned char[width * height * 4];
    for (int y = 0; y < height; y++) {
        int srcRow = height - 1 - y; // flip vertically
        for (int x = 0; x < width; x++) {
            int src = srcRow * rowSize + x * channels;
            int dst = (y * width + x) * 4;
            if (channels >= 3) {
                rgba[dst + 0] = bmpData[src + 2]; // R
                rgba[dst + 1] = bmpData[src + 1]; // G
                rgba[dst + 2] = bmpData[src + 0]; // B
            }
            rgba[dst + 3] = (channels == 4) ? bmpData[src + 3] : 255; // A
        }
    }

    delete[] bmpData;
    return rgba;
}
