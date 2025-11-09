#ifndef MAIN_H
#define MAIN_H

#include <glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>
#include <format>
#include <string>
#include <math.h>
#include <vector>
#include <memory>

#include <WLogger.h>
#include <WFileOps.h>
#include <stb_image.h>

#include "Shader.h"
#include "Camera.h"
#include "Model.h"

// Structure to hold runtime-created objects
struct RenderObject {
    std::unique_ptr<Model> model;
    std::string shaderName;
    glm::vec3 position;
    glm::vec3 rotation;
    glm::vec3 scale;
    
    RenderObject(const std::string& modelPath, const std::string& shader) 
        : model(std::make_unique<Model>(modelPath)), shaderName(shader),
          position(0.0f), rotation(0.0f), scale(1.0f) {}
};

// Global variables
extern std::vector<RenderObject> renderObjects;
extern bool showObjectManagerWindow;
extern bool showShaderManagerWindow;
extern bool cursorEnabled;

// Function declarations
void StopEngine();
GLFWwindow* InitGLFW(uint8_t majorVersion, uint8_t minorVersion, uint32_t startingWindowWidth, uint32_t startingWindowHeight, const std::string& windowTitle, void (*framebufferSizeChangeCallback)(GLFWwindow* window, int32_t width, int32_t height));
void FramebufferSizeChangeCallback(GLFWwindow* window, int32_t width, int32_t height);
void InitGLAD();
void EngineLoop(GLFWwindow* window);
void ProcessInput(GLFWwindow* window);
void MouseCallback(GLFWwindow* window, double xPos, double yPos);
void ScrollCallback(GLFWwindow* window, double xOffset, double yOffset);

#endif
