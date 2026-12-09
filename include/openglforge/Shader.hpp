#pragma once

#include <glad/glad.h>
#include <string_view>

namespace glf {

    class Shader {
    public:
        Shader(std::string_view vertexSource, std::string_view fragmentSource);
        ~Shader();

        Shader(const Shader&) = delete;
        Shader& operator=(const Shader&) = delete;
        Shader(Shader&& other) noexcept;
        Shader& operator=(Shader&& other) noexcept;

        void Use() const;
        void SetBool(std::string_view name, bool value) const;
        void SetInt(std::string_view name, int value) const;
        void SetFloat(std::string_view name, float value) const;

        [[nodiscard]] unsigned int GetID() const { return m_ID; }

    private:
        unsigned int m_ID = 0;
    };

} // namespace glf
