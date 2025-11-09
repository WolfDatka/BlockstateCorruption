#include "Shader.h"

void Shader::LoadShader(const std::string& shaderName) {
    WLogger::Log(std::format("Loading shader called \"{}\"", shaderName));

    std::string vertShaderStr;
    std::string fragShaderStr;

    /* Read shaders from fs */ {
        WLogger::Log("  - Reading");
        /* Read vertex shader */ {
            WLogger::Log("    - Vertex shader");
            try {
                vertShaderStr = WFileOps::ReadFile(std::format("./Shaders/{}/{}.vert", shaderName, shaderName).c_str());
            }
            catch (const std::exception& e) {
                WLogger::Err(e.what());
                return;
            }
        }

        /* Read fragment shader */ {
            WLogger::Log("    - Fragment shader");
            try {
                fragShaderStr = WFileOps::ReadFile(std::format("./Shaders/{}/{}.frag", shaderName, shaderName).c_str());
            }
            catch (const std::exception& e) {
                WLogger::Err(e.what());
                return;
            }
        }
    }

    const char* vertShaderSrc = vertShaderStr.c_str();
    const char* fragShaderSrc = fragShaderStr.c_str();

    uint32_t vertShader = glCreateShader(GL_VERTEX_SHADER);
    uint32_t fragShader = glCreateShader(GL_FRAGMENT_SHADER);
    /* Compile shaders */ {
        WLogger::Log("  - Compiling");
        /* Compile vertex shader */ {
            glShaderSource(vertShader, 1, &vertShaderSrc, NULL);
            WLogger::Log("    - Vertex shader");
            glCompileShader(vertShader);

            int32_t vertSuccess;
            char vertInfoLog[1024];
            glGetShaderiv(vertShader, GL_COMPILE_STATUS, &vertSuccess);
            if (!vertSuccess) {
                glGetShaderInfoLog(vertShader, 1024, NULL, vertInfoLog);
                WLogger::Err(std::format("Failed to compile vertex shader, info log:\n        {}\n", vertInfoLog));
                return;
            }
        }

        /* Compile fragment shader */ {
            glShaderSource(fragShader, 1, &fragShaderSrc, NULL);
            WLogger::Log("    - Fragment shader");
            glCompileShader(fragShader);

            int32_t fragSuccess;
            char fragInfoLog[1024];
            glGetShaderiv(fragShader, GL_COMPILE_STATUS, &fragSuccess);
            if (!fragSuccess) {
                glGetShaderInfoLog(fragShader, 1024, NULL, fragInfoLog);
                WLogger::Err(std::format("Failed to compile fragment shader, info log:\n        {}\n", fragInfoLog));
                return;
            }
        }
    }

    uint32_t shaderProgram = glCreateProgram();
    /* Link shader program */ {
        glAttachShader(shaderProgram, vertShader);
        glAttachShader(shaderProgram, fragShader);
        WLogger::Log("  - Linking shader program");
        glLinkProgram(shaderProgram);

        int32_t progSuccess;
        char progInfoLog[1024];
        glGetProgramiv(shaderProgram, GL_LINK_STATUS, &progSuccess);
        if (!progSuccess) {
            glGetProgramInfoLog(shaderProgram, 1024, NULL, progInfoLog);
            WLogger::Err(std::format("Failed to link shader program, info log:\n        {}\n", progInfoLog));
            return;
        }
    }

    /* Cleaning up */ {
        glDeleteShader(vertShader);
        glDeleteShader(fragShader);
    }

    WLogger::Log(std::format("  ! Finished loading shader called \"{}\"", shaderName));
    this->ID = shaderProgram;
}

Shader::Shader(const std::string& shaderName) {
    this->LoadShader(shaderName.c_str());
}

void Shader::Use() const {
    glUseProgram(this->ID);
}


void Shader::SetBool(const char* name, const bool val) {
    glUniform1i(glGetUniformLocation(this->ID, name), (int)val);
}
void Shader::SetInt(const char* name, const int val) {
    glUniform1i(glGetUniformLocation(this->ID, name), val);
}
void Shader::SetFloat(const char* name, const float val) {
    glUniform1f(glGetUniformLocation(this->ID, name), val);
}
void Shader::SetFVec3(const char* name, const float v0, const float v1, const float v2) {
    glUniform3f(glGetUniformLocation(this->ID, name), v0, v1, v2);
}
void Shader::SetFVec3(const char* name, const glm::vec3& val) {
    glUniform3f(glGetUniformLocation(this->ID, name), val.x, val.y, val.z);
}
void Shader::SetFMatrix3(const char* name, const glm::mat3& val) {
    glUniformMatrix3fv(glGetUniformLocation(this->ID, name), 1, GL_FALSE, glm::value_ptr(val));
}
void Shader::SetFMatrix4(const char* name, const glm::mat4& val) {
    glUniformMatrix4fv(glGetUniformLocation(this->ID, name), 1, GL_FALSE, glm::value_ptr(val));
}
