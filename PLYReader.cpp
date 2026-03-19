#include "PLYReader.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <string>
#include <vector>

void readPLYFile(std::string fname, std::vector<VertexData>& vertices, std::vector<TriData>& faces)
{
    vertices.clear();
    faces.clear();

    std::ifstream file(fname);
    if (!file.is_open()) {
        std::cerr << "Could not open PLY file: " << fname << std::endl;
        return;
    }

    std::string line;
    int vertexCount = 0;
    int faceCount = 0;
    std::vector<std::string> vertexProperties;
    bool readingVertexProperties = false;

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string word;
        ss >> word;

        if (word == "element") {
            std::string type;
            ss >> type;

            if (type == "vertex") {
                ss >> vertexCount;
                readingVertexProperties = true;
            }
            else if (type == "face") {
                ss >> faceCount;
                readingVertexProperties = false;
            }
            else {
                readingVertexProperties = false;
            }
        }
        else if (word == "property" && readingVertexProperties) {
            std::string type, name;
            ss >> type >> name;
            vertexProperties.push_back(name);
        }
        else if (word == "end_header") {
            break;
        }
    }

    for (int i = 0; i < vertexCount; i++) {
        if (!std::getline(file, line)) {
            std::cerr << "Unexpected end of file while reading vertices in " << fname << std::endl;
            return;
        }

        std::stringstream ss(line);
        std::vector<float> values;
        float value;

        while (ss >> value) {
            values.push_back(value);
        }

        VertexData v;

        for (size_t j = 0; j < vertexProperties.size() && j < values.size(); j++) {
            const std::string& prop = vertexProperties[j];

            if (prop == "x") v.x = values[j];
            else if (prop == "y") v.y = values[j];
            else if (prop == "z") v.z = values[j];
            else if (prop == "nx") v.nx = values[j];
            else if (prop == "ny") v.ny = values[j];
            else if (prop == "nz") v.nz = values[j];
            else if (prop == "red") v.r = values[j] / 255.0f;
            else if (prop == "green") v.g = values[j] / 255.0f;
            else if (prop == "blue") v.b = values[j] / 255.0f;
            else if (prop == "u" || prop == "s") v.u = values[j];
            else if (prop == "v" || prop == "t") v.v = values[j];
        }

        vertices.push_back(v);
    }

    for (int i = 0; i < faceCount; i++) {
        if (!std::getline(file, line)) {
            std::cerr << "Unexpected end of file while reading faces in " << fname << std::endl;
            return;
        }

        std::stringstream ss(line);
        int count;
        unsigned int a, b, c;

        ss >> count >> a >> b >> c;

        if (count == 3) {
            faces.push_back(TriData(a, b, c));
        }
    }

    std::cout << "Loaded PLY file: " << fname
              << " | Vertices: " << vertices.size()
              << " | Faces: " << faces.size() << std::endl;
}
