#ifndef W_SHADER_H
#define W_SHADER_H

#include <glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <format>
#include <string>

#include <WLogger.h>
#include <WFileOps.h>

class Shader {
private:
    uint32_t ID;
    bool errorCreatingShader = false;

    void LoadShader(const std::string& shaderName);

public:
    Shader(const std::string& shaderName);

    void Use() const;

    void SetBool(    const char* name, const bool val);
    void SetInt(     const char* name, const int val);
    void SetFloat(   const char* name, const float val);
    void SetFVec3(   const char* name, const float v0, const float v1, const float v2);
    void SetFVec3(   const char* name, const glm::vec3& val);
    void SetFMatrix3(const char* name, const glm::mat3& val);
    void SetFMatrix4(const char* name, const glm::mat4& val);
};

#endif
