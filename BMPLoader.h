#pragma once
#include <string>

// Loads a BMP file into an RGBA byte array. Returns the data (caller frees), sets width and height.
unsigned char* loadARGB_BMP(const std::string& filename, int& width, int& height);
