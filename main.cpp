// Suppress macOS OpenGL deprecation warnings
#ifdef __APPLE__
#define GL_SILENCE_DEPRECATION
#endif

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <iostream>
#include <vector>
#include <memory>
#include <cmath>

#include "TexturedMesh.h"

// -----------------------------------------------------------------------
// Camera state
// -----------------------------------------------------------------------
glm::vec3 camPos(0.5f, 0.4f, 0.5f);
float camYaw = 180.0f; // degrees; 180 = looking toward -Z initially

const float MOVE_SPEED   = 0.05f;
const float ROTATE_SPEED = 3.0f;   // degrees per frame

// -----------------------------------------------------------------------
// Input handling (called every frame)
// -----------------------------------------------------------------------
void handleInput(GLFWwindow* window) {
    // Derive forward direction from yaw
    float radYaw = glm::radians(camYaw);
    glm::vec3 forward(sinf(radYaw), 0.0f, cosf(radYaw));
    // Note: we negate because yaw=0 is +Z axis; forward should be into scene

    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
        camPos -= forward * MOVE_SPEED;   // move in -Z direction initially
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
        camPos += forward * MOVE_SPEED;
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
        camYaw += ROTATE_SPEED;           // counter-clockwise
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
        camYaw -= ROTATE_SPEED;

    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, GLFW_TRUE);
}

// -----------------------------------------------------------------------
// Build View matrix from camera state
// -----------------------------------------------------------------------
glm::mat4 buildView() {
    float radYaw = glm::radians(camYaw);
    glm::vec3 forward(-sinf(radYaw), 0.0f, -cosf(radYaw));
    glm::vec3 up(0.0f, 1.0f, 0.0f);
    glm::vec3 target = camPos + forward;
    return glm::lookAt(camPos, target, up);
}

// -----------------------------------------------------------------------
// Main
// -----------------------------------------------------------------------
int main() {
    if (!glfwInit()) {
        std::cerr << "GLFW init failed\n";
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    GLFWwindow* window = glfwCreateWindow(900, 600, "Link's House - CS3388 A4", nullptr, nullptr);
    if (!window) {
        std::cerr << "Window creation failed\n";
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) {
        std::cerr << "GLEW init failed\n";
        return -1;
    }

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Sky-blue clear color (matches the screenshots)
    glClearColor(0.25f, 0.25f, 0.55f, 1.0f);

    // -----------------------------------------------------------------------
    // Load all meshes
    // The path prefix assumes the program is run from the project directory
    // where a "LinksHouse/" subfolder exists.
    // -----------------------------------------------------------------------
    const std::string base = "LinksHouse/";

    // Opaque meshes first
    std::vector<std::unique_ptr<TexturedMesh>> opaqueMeshes;
    opaqueMeshes.push_back(std::make_unique<TexturedMesh>(base + "Walls.ply",        base + "walls.bmp"));
    opaqueMeshes.push_back(std::make_unique<TexturedMesh>(base + "Floor.ply",        base + "floor.bmp"));
    opaqueMeshes.push_back(std::make_unique<TexturedMesh>(base + "Table.ply",        base + "table.bmp"));
    opaqueMeshes.push_back(std::make_unique<TexturedMesh>(base + "Patio.ply",        base + "patio.bmp"));
    opaqueMeshes.push_back(std::make_unique<TexturedMesh>(base + "WoodObjects.ply",  base + "woodobjects.bmp"));
    opaqueMeshes.push_back(std::make_unique<TexturedMesh>(base + "Bottles.ply",      base + "bottles.bmp"));
    opaqueMeshes.push_back(std::make_unique<TexturedMesh>(base + "WindowBG.ply",     base + "windowbg.bmp"));

    // Transparent meshes rendered last
    std::vector<std::unique_ptr<TexturedMesh>> transparentMeshes;
    transparentMeshes.push_back(std::make_unique<TexturedMesh>(base + "DoorBG.ply",       base + "doorbg.bmp"));
    transparentMeshes.push_back(std::make_unique<TexturedMesh>(base + "MetalObjects.ply", base + "metalobjects.bmp"));
    transparentMeshes.push_back(std::make_unique<TexturedMesh>(base + "Curtains.ply",     base + "curtains.bmp"));

    // Projection matrix (45° vertical FOV, aspect 900/600)
    glm::mat4 projection = glm::perspective(glm::radians(45.0f), 900.0f / 600.0f, 0.01f, 100.0f);

    // -----------------------------------------------------------------------
    // Render loop
    // -----------------------------------------------------------------------
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        handleInput(window);

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 view = buildView();
        glm::mat4 MVP  = projection * view; // model = identity (world space)

        // Draw opaque objects
        glDepthMask(GL_TRUE);
        for (auto& mesh : opaqueMeshes)
            mesh->draw(MVP);

        // Draw transparent objects (depth writes off to avoid ordering artifacts)
        glDepthMask(GL_FALSE);
        for (auto& mesh : transparentMeshes)
            mesh->draw(MVP);
        glDepthMask(GL_TRUE);

        glfwSwapBuffers(window);
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
