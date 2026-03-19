# CS3388 Assignment 4 — Link's House
## README

---

### What I Did

This program loads and renders a textured 3D scene (Link's House from Zelda) using OpenGL 3.3 Core Profile. The user can explore the scene using a first-person camera controlled via the arrow keys.

### Screenshots 
- **Screenshot 1**
    - Backed up from the origin spot with no rotations.
    - The door and curtains are vidible along with half of the center stump.
    - There are visible rakes and a rope on the right hand side of the screenshot
- **Screenshot 2**
    - From the posiiton screenshot 1 was take the positioning is rotated slightly to the left leaving the rakes, rope, sink along with its mirror visible.

#### Camera
- **Initial position:** (0.5, 0.4, 0.5) in world space.
- **Initial direction:** (0, 0, −1) — looking into the house interior.
- **Up arrow:** Move forward in the direction the camera currently faces (`camPos -= forward * 0.05`).
- **Down arrow:** Move backward.
- **Left arrow:** Rotate counter-clockwise by 3° per frame (increments `camYaw`).
- **Right arrow:** Rotate clockwise by 3° per frame (decrements `camYaw`).
- The camera is free-roaming — it can pass through walls ("ghost mode").
- The View matrix is rebuilt each frame via `glm::lookAt` using the current position and a forward vector derived from `camYaw`.

#### File Reading (PLYReader)
- `readPLYFile` parses the ASCII PLY header to discover `vertexCount`, `faceCount`, and the ordered list of vertex properties.
- It then reads vertices line-by-line, mapping each property by name (x, y, z, nx, ny, nz, red, green, blue, u, v) to the appropriate field in `VertexData`.
- Finally it reads face lines of the form `3 a b c` into `TriData` structs.
- The reader is property-order-agnostic — it works for any ordering of the listed properties.

#### TexturedMesh
- Constructor: reads PLY data → builds flat position, texcoord, and normal arrays → uploads to three VBOs → uploads face indices to an EBO → binds everything in a VAO (so `glVertexAttribPointer` is called only once) → loads the BMP texture → compiles and links vertex/fragment shaders.
- The V texture coordinate is flipped (`1.0f - v`) when building the texcoord VBO. This is necessary because the PLY files were exported from Blender using the OpenGL UV convention (V=0 at bottom), but `loadARGB_BMP` vertically flips the BMP on load (converting bottom-up BMP storage to top-down GPU memory), which inverts the V axis. Flipping V at the VBO stage corrects this mismatch.
- `draw(MVP)`: sets the shader, uploads the MVP and M uniforms, binds the texture, binds the VAO, and calls `glDrawElements`.

#### Rendering Order
- Opaque meshes rendered first with depth writes enabled.
- Transparent meshes (DoorBG, MetalObjects, Curtains) rendered last with `glDepthMask(GL_FALSE)` and `glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA)`.

#### Shaders
- Vertex shader: applies `MVP` matrix to position; passes `texCoord` and transformed normal through.
- Fragment shader: samples the bound 2D texture and applies simple diffuse lighting (ambient 0.5 + diffuse 0.6) using the vertex normal and a fixed light direction, giving the scene depth and matching the brightness of the reference screenshots.

---

### Screenshots

**Screenshot 1 — Central table area**
Camera position approximately (0.5, 0.4, 0.5), looking toward −Z (default starting view).
You can see the large central stump table, wood-textured walls, and items on shelves.

**Screenshot 2 — Looking toward the door**
Camera rotated ~90° clockwise from the default view.
The transparent door background and curtains are visible, showing correct blending.

---

### Known Bugs / Limitations

- No collision detection — the camera can fly through walls.
- Camera only rotates in the horizontal (Y) plane — no pitch control.
- BMP loader handles 32-bit BI_BITFIELDS BMPs (the format used by all provided assets).

---

### How to Compile

#### Prerequisites

**macOS (Homebrew):**
```bash
brew install glew glfw glm
```

**Linux (apt):**
```bash
sudo apt install libglew-dev libglfw3-dev libglm-dev
```

#### Build with Make (works on both macOS and Linux)
```bash
make
./a4
```
The Makefile auto-detects the OS and sets the correct include paths and library flags. The executable is named `a4` to avoid a naming conflict with the `LinksHouse/` asset folder.

#### Build with CMake
```bash
mkdir build && cd build
cmake ..
make
cp ../vertex.glsl ../fragment.glsl .
cp -r ../LinksHouse .
./a4
```

#### Controls
| Key        | Action                          |
|------------|---------------------------------|
| ↑ Up       | Move forward                    |
| ↓ Down     | Move backward                   |
| ← Left     | Rotate left (counter-clockwise) |
| → Right    | Rotate right (clockwise)        |
| ESC        | Quit                            |

---

### File List
| File                    | Purpose                                          |
|-------------------------|--------------------------------------------------|
| `main.cpp`              | Window setup, render loop, camera, MVP           |
| `PLYReader.h/cpp`       | PLY file parser                                  |
| `TexturedMesh.h/cpp`    | TexturedMesh class (VAO, VBO, texture, shaders)  |
| `BMPLoader.h/cpp`       | BMP image loader (32-bit BI_BITFIELDS)           |
| `vertex.glsl`           | Vertex shader (MVP transform, normal passthrough)|
| `fragment.glsl`         | Fragment shader (texture + diffuse lighting)     |
| `CMakeLists.txt`        | CMake build script                               |
| `Makefile`              | Make build script (macOS + Linux)                |
| `LinksHouse/`           | PLY mesh files + BMP textures (provided)         |
