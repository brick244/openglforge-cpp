# openglforge-cpp

![License: GPL v3](https://shields.io/badge/License-GPLv3-blue.svg)
![C++20](https://shields.io/badge/C%2B%2B-20-00599C?logo=c%2B%2B&logoColor=white)
![OpenGL](https://shields.io/badge/OpenGL-3.3%20Core-5586A4?logo=opengl&logoColor=white)
![CMake](https://shields.io/badge/CMake-3.20%2B-064F8C?logo=cmake&logoColor=white)

A lightweight, modular C++20 utility library and build-time asset toolkit for **OpenGL 3.3 Core** graphics development.

Designed with a low-level, zero-overhead mindset: `openglforge-cpp` provides move-only RAII wrappers for core OpenGL objects (`Shader`, `VertexArray`, `VertexBuffer`, `IndexBuffer`, `Texture2D`, `Framebuffer`), automatic build-time GLSL embedding, and automatic runtime asset synchronization.

---
> **Note:** This is a personal learning project built while exploring OpenGL 3.3 Core, modern C++20, and CMake. Feedback, suggestions, and code reviews are very welcome!
> 
> **Project Status — Officially Complete (`v1.0.0`):**
> `openglforge-cpp` is now **officially finished** and has reached all of its planned goals! Thank you to everyone who checked out the project, left feedback, or followed its development. Moving forward, I will be focusing on deepening my C++ knowledge and transitioning to **WebGPU** in C++ to build modern 3D graphics engines.

## Features

- **Zero-Overhead Move-Only RAII Wrappers (`namespace glf`):** Clean abstractions for `Shader`, `VertexArray` (VAO), `VertexBuffer` (VBO), `IndexBuffer` (EBO), `Texture2D`, and `Framebuffer` (FBO) following the C++20 Rule of 5 (`glDelete*` on destruction, move-enabled, copy-disabled).
- **Off-Screen Rendering (`glf::Framebuffer`):** Complete FBO wrapper with an `RGBA8` color texture attachment, `GL_DEPTH24_STENCIL8` renderbuffer, and dynamic `Resize(width, height)` support—ideal for post-processing and Dear ImGui viewports.
- **Automatic Build-Time Shader Packer (`shader_packer`):** Recursively scans your `glsl/` folder at build time and generates `ShaderSources.hpp` containing `inline constexpr const char*` raw string literals inside `namespace glf::shaders`.
- **Texture2D Loader (`stb_image`):** Supports 1-, 3-, and 4-channel images with mipmap generation, texture slot binding (`Bind(slot)`), and proper `GL_UNPACK_ALIGNMENT` handling.
- **Zero-Boilerplate CMake Auto-Setup:** Linking `openglforge::openglforge` automatically configures shader packing and syncs your `assets/` folder next to your executable on every build.

---
![openglforge-cpp demo](assets/screenshot.png)

## Quick Start Tutorial

### 1. Project Structure
Add `openglforge-cpp` inside your project (e.g., as a Git submodule or subdirectory) and organize your `glsl/`, `assets/`, and `src/` folders:

```text
MyOpenGLApp/
├── CMakeLists.txt
├── assets/
│   └── textures/
│       └── wall.png
├── glsl/
│   ├── default.vert.glsl
│   └── default.frag.glsl
├── src/
│   ├── glad.c
│   └── main.cpp
└── external/
    └── openglforge-cpp/
```

### 2. Configure `CMakeLists.txt`
Link `openglforge::openglforge` to your executable target. CMake will automatically detect the `glsl/` and `assets/` folders in your project root:

```cmake
cmake_minimum_required(VERSION 3.26)
project(MyOpenGLApp LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(glfw3 REQUIRED)

add_executable(app
    src/main.cpp
    src/glad.c
)

# Add openglforge-cpp (automatically sets up shader_packer and assets sync)
add_subdirectory(external/openglforge-cpp)
target_link_libraries(app PRIVATE glfw openglforge::openglforge)
```

### 3. Write Your Shaders (`glsl/`)
Create `glsl/default.vert.glsl`:
```glsl
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTexCoord;

out vec2 TexCoord;

void main()
{
    gl_Position = vec4(aPos, 1.0);
    TexCoord = aTexCoord;
}
```

Create `glsl/default.frag.glsl`:
```glsl
#version 330 core
out vec4 FragColor;

in vec2 TexCoord;
uniform sampler2D u_Texture;

void main()
{
    FragColor = texture(u_Texture, TexCoord);
}
```

### 4. Use in C++ (`src/main.cpp`)
Include `openglforge/openglforge.hpp` and the auto-generated `ShaderSources.hpp`. Every `<name>.glsl` file inside `glsl/` becomes `glf::shaders::<name>` (with dots replaced by underscores):

```cpp
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

#include "openglforge/openglforge.hpp"
#include "ShaderSources.hpp"

int main()
{
    if (!glfwInit()) return -1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(800, 600, "openglforge-cpp Demo", nullptr, nullptr);
    if (!window) {
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) {
        std::cerr << "Failed to initialize GLAD\n";
        return -1;
    }

    // RAII scope: destroys all GPU resources before glfwTerminate()
    {
        float vertices[] = {
            // Positions          // UVs
             0.5f,  0.5f, 0.0f,   1.0f, 1.0f,
             0.5f, -0.5f, 0.0f,   1.0f, 0.0f,
            -0.5f, -0.5f, 0.0f,   0.0f, 0.0f,
            -0.5f,  0.5f, 0.0f,   0.0f, 1.0f
        };

        unsigned int indices[] = {
            0, 1, 3,
            1, 2, 3
        };

        glf::VertexArray vao;
        vao.Bind();

        glf::VertexBuffer vbo(vertices, sizeof(vertices));
        glf::IndexBuffer ebo(indices, 6);

        vao.LinkAttrib(0, 3, GL_FLOAT, 5 * sizeof(float), (void*)0);
        vao.LinkAttrib(1, 2, GL_FLOAT, 5 * sizeof(float), (void*)(3 * sizeof(float)));

        vao.Unbind();
        vbo.Unbind();
        ebo.Unbind();

        glf::Shader shader(glf::shaders::default_vert, glf::shaders::default_frag);
        glf::Texture2D texture("assets/textures/wall.png");

        shader.Use();
        shader.SetInt("u_Texture", 0);

        while (!glfwWindowShouldClose(window))
        {
            glClearColor(0.1f, 0.12f, 0.16f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);

            shader.Use();
            texture.Bind(0);
            vao.Bind();

            glDrawElements(GL_TRIANGLES, ebo.GetCount(), GL_UNSIGNED_INT, nullptr);

            glfwSwapBuffers(window);
            glfwPollEvents();
        }
    }

    glfwTerminate();
    return 0;
}
```

---

## Off-Screen Rendering & Dear ImGui Viewports (`glf::Framebuffer`)

`glf::Framebuffer` encapsulates an OpenGL Framebuffer Object (FBO) with an `RGBA8` color texture and a `GL_DEPTH24_STENCIL8` renderbuffer. Calling `Bind()` automatically updates `glViewport` to match the FBO dimensions, while `Resize()` safely recreates attachments when dimensions change (ignoring `0x0` sizes).

```cpp
// Inside your RAII scope, before the render loop:
glf::Framebuffer fbo(800, 600);
ImVec2 viewportSize = { 800.0f, 600.0f };

// Inside your render loop:
if (viewportSize.x > 0.0f && viewportSize.y > 0.0f &&
    (fbo.GetWidth() != static_cast<uint32_t>(viewportSize.x) ||
     fbo.GetHeight() != static_cast<uint32_t>(viewportSize.y)))
{
    fbo.Resize(static_cast<uint32_t>(viewportSize.x), static_cast<uint32_t>(viewportSize.y));
}

// 1. Render scene off-screen into the FBO
fbo.Bind();
glClearColor(0.1f, 0.12f, 0.16f, 1.0f);
glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

shader.Use();
texture.Bind(0);
vao.Bind();
glDrawElements(GL_TRIANGLES, ebo.GetCount(), GL_UNSIGNED_INT, nullptr);
fbo.Unbind();

// 2. Restore default framebuffer viewport and display FBO texture in ImGui
int displayW, displayH;
glfwGetFramebufferSize(window, &displayW, &displayH);
glViewport(0, 0, displayW, displayH);

ImGui::Begin("Viewport");
viewportSize = ImGui::GetContentRegionAvail();
ImGui::Image(
    reinterpret_cast<void*>(static_cast<uintptr_t>(fbo.GetColorAttachmentID())),
    viewportSize,
    ImVec2{ 0, 1 }, // Flip UVs vertically (OpenGL bottom-left vs ImGui top-left)
    ImVec2{ 1, 0 }
);
ImGui::End();
```

---

## How `shader_packer` Works Under the Hood

Whenever you build your project, CMake checks if any `.glsl` file in your `glsl/` folder has changed. If so, it runs `shader_packer` to generate `ShaderSources.hpp` in your build directory:

```cpp
// Auto-generated by openglforge shader_packer. Do not edit manually.
#pragma once

namespace glf::shaders {

inline constexpr const char* default_vert = R"GLF_SHADER(
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTexCoord;

out vec2 TexCoord;

void main()
{
    gl_Position = vec4(aPos, 1.0);
    TexCoord = aTexCoord;
}
)GLF_SHADER";

} // namespace glf::shaders
```

---

## Roadmap

- [x] RAII `Shader` wrapper & build-time `shader_packer`
- [x] `VertexBuffer`, `IndexBuffer` (EBO), and `VertexArray` (VAO) abstractions
- [x] `Texture2D` loader with `stb_image`
- [x] `Framebuffer` wrapper for off-screen rendering & ImGui viewports (`v1.0.0`)

---

## License

This project is licensed under the **GNU General Public License v3.0** — see the [LICENSE](LICENSE) file for details.
