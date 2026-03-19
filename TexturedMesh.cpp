#include "TexturedMesh.h"
#include "PLYReader.h"
#include "BMPLoader.h"
#include <glm/gtc/type_ptr.hpp>
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>

TexturedMesh::TexturedMesh(const std::string& plyFile, const std::string& bmpFile) {
    // Load mesh data
    std::vector<VertexData> vertices;
    std::vector<TriData> faces;
    readPLYFile(plyFile, vertices, faces);

    // Build flat arrays
    std::vector<float> positions;
    std::vector<float> texCoords;
    positions.reserve(vertices.size() * 3);
    texCoords.reserve(vertices.size() * 2);

    for (const auto& v : vertices) {
        positions.push_back(v.x);
        positions.push_back(v.y);
        positions.push_back(v.z);
        texCoords.push_back(v.u);
        texCoords.push_back(1.0f - v.v); // flip V to match BMP vertical flip
    }

    std::vector<float> normals;
    normals.reserve(vertices.size() * 3);
    for (const auto& v : vertices) {
        normals.push_back(v.nx);
        normals.push_back(v.ny);
        normals.push_back(v.nz);
    }

    std::vector<unsigned int> indices;
    indices.reserve(faces.size() * 3);
    for (const auto& f : faces) {
        indices.push_back(f.a);
        indices.push_back(f.b);
        indices.push_back(f.c);
    }
    indexCount = (int)indices.size();

    // Create VAO
    glGenVertexArrays(1, &vaoID);
    glBindVertexArray(vaoID);

    // Position VBO - attribute 0
    glGenBuffers(1, &posVBO);
    glBindBuffer(GL_ARRAY_BUFFER, posVBO);
    glBufferData(GL_ARRAY_BUFFER, positions.size() * sizeof(float), positions.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, nullptr);
    glEnableVertexAttribArray(0);

    // TexCoord VBO - attribute 1
    glGenBuffers(1, &texVBO);
    glBindBuffer(GL_ARRAY_BUFFER, texVBO);
    glBufferData(GL_ARRAY_BUFFER, texCoords.size() * sizeof(float), texCoords.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 0, nullptr);
    glEnableVertexAttribArray(1);

    // Normal VBO - attribute 2
    glGenBuffers(1, &normalVBO);
    glBindBuffer(GL_ARRAY_BUFFER, normalVBO);
    glBufferData(GL_ARRAY_BUFFER, normals.size() * sizeof(float), normals.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 0, nullptr);
    glEnableVertexAttribArray(2);

    // Element Buffer (face indices)
    glGenBuffers(1, &eboID);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, eboID);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

    glBindVertexArray(0);

    // Load texture
    int texWidth, texHeight;
    unsigned char* texData = loadARGB_BMP(bmpFile, texWidth, texHeight);

    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, texWidth, texHeight, 0, GL_RGBA, GL_UNSIGNED_BYTE, texData);
    glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    delete[] texData;

    // Load shaders
    shaderProgram = loadShaders("vertex.glsl", "fragment.glsl");
}

TexturedMesh::~TexturedMesh() {
    glDeleteBuffers(1, &posVBO);
    glDeleteBuffers(1, &texVBO);
    glDeleteBuffers(1, &normalVBO);
    glDeleteBuffers(1, &eboID);
    glDeleteTextures(1, &textureID);
    glDeleteVertexArrays(1, &vaoID);
    glDeleteProgram(shaderProgram);
}

void TexturedMesh::draw(const glm::mat4& MVP) {
    glUseProgram(shaderProgram);

    GLint mvpLoc = glGetUniformLocation(shaderProgram, "MVP");
    glUniformMatrix4fv(mvpLoc, 1, GL_FALSE, glm::value_ptr(MVP));

    // Model matrix is identity (objects are in world space already)
    glm::mat4 M = glm::mat4(1.0f);
    GLint mLoc = glGetUniformLocation(shaderProgram, "M");
    glUniformMatrix4fv(mLoc, 1, GL_FALSE, glm::value_ptr(M));

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textureID);
    glUniform1i(glGetUniformLocation(shaderProgram, "texSampler"), 0);

    glBindVertexArray(vaoID);
    glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, nullptr);
    glBindVertexArray(0);
}

GLuint TexturedMesh::compileShader(GLenum type, const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "Cannot open shader: " << path << std::endl;
        return 0;
    }
    std::stringstream ss;
    ss << file.rdbuf();
    std::string src = ss.str();
    const char* cstr = src.c_str();

    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &cstr, nullptr);
    glCompileShader(shader);

    GLint ok;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[512];
        glGetShaderInfoLog(shader, 512, nullptr, log);
        std::cerr << "Shader compile error (" << path << "): " << log << std::endl;
    }
    return shader;
}

GLuint TexturedMesh::loadShaders(const std::string& vertPath, const std::string& fragPath) {
    GLuint vert = compileShader(GL_VERTEX_SHADER, vertPath);
    GLuint frag = compileShader(GL_FRAGMENT_SHADER, fragPath);

    GLuint prog = glCreateProgram();
    glAttachShader(prog, vert);
    glAttachShader(prog, frag);
    glLinkProgram(prog);

    GLint ok;
    glGetProgramiv(prog, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[512];
        glGetProgramInfoLog(prog, 512, nullptr, log);
        std::cerr << "Shader link error: " << log << std::endl;
    }

    glDeleteShader(vert);
    glDeleteShader(frag);
    return prog;
}
