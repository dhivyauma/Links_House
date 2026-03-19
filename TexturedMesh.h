#pragma once
#ifdef __APPLE__
#define GL_SILENCE_DEPRECATION
#endif
#include <string>
#include <GL/glew.h>
#include <glm/glm.hpp>

class TexturedMesh {
public:
    TexturedMesh(const std::string& plyFile, const std::string& bmpFile);
    ~TexturedMesh();
    void draw(const glm::mat4& MVP);

private:
    GLuint vaoID;
    GLuint posVBO;
    GLuint texVBO;
    GLuint normalVBO;
    GLuint eboID;
    GLuint textureID;
    GLuint shaderProgram;
    int indexCount;

    GLuint loadShaders(const std::string& vertPath, const std::string& fragPath);
    GLuint compileShader(GLenum type, const std::string& path);
};
