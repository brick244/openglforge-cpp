# openglforge-cpp

Lightweight, modular C++ utility library and build-time asset toolkit for **OpenGL 3.3 Core** graphics development.

## Features (Planned & In Progress)
- **Shader Management:** RAII-compliant GLSL shader loading, compilation checks, and hot-reloading support.
- **Asset Baking Tools:** Build-time utilities to pack/embed GLSL shaders and binary assets directly into C++ executables.
- **Low-Level Utilities:** Fast file I/O, logging (`stdout`/`stderr`), and memory helpers designed for custom engines.

## Requirements
- C++20 compatible compiler (`g++` or `clang++`)
- CMake 3.20+
- OpenGL 3.3 Core loader (e.g., GLAD)

## Integration (CMake)
Add `openglforge-cpp` as a subdirectory in your project:

```cmake
add_subdirectory(external/openglforge-cpp)
target_link_libraries(YourProject PRIVATE openglforge::openglforge)
```

## License
This project is licensed under the **GNU General Public License v3.0** — see the [LICENSE](LICENSE) file for details.

