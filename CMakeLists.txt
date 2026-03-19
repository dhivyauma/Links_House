cmake_minimum_required(VERSION 3.10)
project(LinksHouse)

set(CMAKE_CXX_STANDARD 17)

find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)
find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)

add_executable(LinksHouse
    main.cpp
    PLYReader.cpp
    TexturedMesh.cpp
    BMPLoader.cpp
)

target_include_directories(LinksHouse PRIVATE
    ${OPENGL_INCLUDE_DIRS}
    ${GLEW_INCLUDE_DIRS}
)

target_link_libraries(LinksHouse
    ${OPENGL_LIBRARIES}
    GLEW::GLEW
    glfw
    glm::glm
)

# Copy shader files and LinksHouse assets to build directory
configure_file(${CMAKE_SOURCE_DIR}/vertex.glsl   ${CMAKE_BINARY_DIR}/vertex.glsl   COPYONLY)
configure_file(${CMAKE_SOURCE_DIR}/fragment.glsl  ${CMAKE_BINARY_DIR}/fragment.glsl COPYONLY)
