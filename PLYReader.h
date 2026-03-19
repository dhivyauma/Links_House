#pragma once
#include <string>
#include <vector>

struct VertexData {
    float x = 0, y = 0, z = 0;
    float nx = 0, ny = 0, nz = 0;
    float r = 1, g = 1, b = 1;
    float u = 0, v = 0;
};

struct TriData {
    unsigned int a, b, c;
    TriData(unsigned int a, unsigned int b, unsigned int c) : a(a), b(b), c(c) {}
};

void readPLYFile(std::string fname, std::vector<VertexData>& vertices, std::vector<TriData>& faces);
