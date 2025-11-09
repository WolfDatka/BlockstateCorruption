#include "Main.h"

float windowWidth =  800.f;
float windowHeight = 600.f;

float deltaTime = 0.f;
float lastFrame = 0.f;
float lastX = windowWidth  / 2;
float lastY = windowHeight / 2;

Camera* cam;

float  fpsUpdateInterval = 3.f;
double fpsTimer          = 0.f;
int    frameCount        = 0;
float  currentFps        = 0.f;
double frameTimeSum      = 0.f;
int    frameTimeCount    = 0;
double averageFrameTime;
double currentFrame;
double endTime;
double frameTime;

int main() {
    GLFWwindow* window = InitGLFW(4, 5, windowWidth, windowHeight, "OpenGL", FramebufferSizeChangeCallback);
    InitGLAD();

    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    FramebufferSizeChangeCallback(window, windowWidth, windowHeight);
    glfwSetCursorPosCallback(window, MouseCallback);
    glfwSetScrollCallback(window, ScrollCallback);

    EngineLoop(window);

    StopEngine();
    exit(0);
}

void StopEngine() {
    WLogger::Warn("StopEngine was called => stopping game");
    glfwTerminate();
}

GLFWwindow* InitGLFW(uint8_t majorVersion, uint8_t minorVersion, uint32_t startingWindowWidth, uint32_t startingWindowHeight, const std::string& windowTitle, void (*framebufferSizeChangeCallback)(GLFWwindow* window, int32_t width, int32_t height)) {
    glfwInit();

    WLogger::Log(std::format("Initing GLFW with version: {}.{} core", majorVersion, minorVersion));
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, majorVersion);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, minorVersion);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    WLogger::Log(std::format("Creating window:\n        - Size: ({}, {})\n        - Title: {}", startingWindowWidth, startingWindowHeight, windowTitle));
    GLFWwindow* window = glfwCreateWindow(startingWindowWidth, startingWindowHeight, windowTitle.c_str(), NULL, NULL);
    if (window == NULL) {
        WLogger::Err("Failed to create GLFW window");
        StopEngine();
        exit(-1);
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebufferSizeChangeCallback);

    return window;
}

void FramebufferSizeChangeCallback(GLFWwindow* window, int32_t width, int32_t height) {
    WLogger::Log(std::format("Window size changed to: ({}, {})", width, height));
    glViewport(0, 0, width, height);
}

void InitGLAD() {
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        WLogger::Err("Failed to initialize GLAD");
        StopEngine();
        exit(-1);
    }
}

void EngineLoop(GLFWwindow* window) {
    /*
    float vertices[] = {
        // Front face
        0.f, 0.f, 0.f,
        1.f, 0.f, 0.f,
        1.f, 1.f, 0.f,
        0.f, 1.f, 0.f,

        // Back face
        0.f, 0.f, -1.f,
        1.f, 0.f, -1.f,
        1.f, 1.f, -1.f,
        0.f, 1.f, -1.f,
    };
    */

    /*
    uint32_t indices[] = {
        // Front face
        0, 1, 2,
        0, 2, 3,

        // Bottom face
        0, 4, 1,
        1, 4, 5,

        // Right face
        5, 6, 1,
        1, 6, 2,

        // Top face
        2, 6, 3,
        3, 6, 7,

        // Left face
        7, 4, 3,
        3, 4, 0,

        // Back face
        4, 7, 5,
        5, 7, 6,
    };
    */

    float vertices[] = {
        // positions          // normals           // texture coords
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f,  0.0f,
         0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f,  0.0f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f,  1.0f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f,  1.0f,
        -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f,  1.0f,
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f,  0.0f,

        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.0f,  0.0f,
         0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  1.0f,  0.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  1.0f,  1.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  1.0f,  1.0f,
        -0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.0f,  1.0f,
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.0f,  0.0f,

        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  1.0f,  0.0f,
        -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  1.0f,  1.0f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0f,  1.0f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0f,  1.0f,
        -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.0f,  0.0f,
        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  1.0f,  0.0f,

         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  1.0f,  0.0f,
         0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  1.0f,  1.0f,
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.0f,  1.0f,
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.0f,  1.0f,
         0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.0f,  0.0f,
         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  1.0f,  0.0f,

        -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.0f,  1.0f,
         0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  1.0f,  1.0f,
         0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  1.0f,  0.0f,
         0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  1.0f,  0.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.0f,  0.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.0f,  1.0f,

        -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.0f,  1.0f,
         0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  1.0f,  1.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  1.0f,  0.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  1.0f,  0.0f,
        -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.0f,  0.0f,
        -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.0f,  1.0f
    };

    uint32_t VBO, cubeVAO, lightCubeVAO;
    /* Set up testing cubes */ {
        glGenVertexArrays(1, &cubeVAO);
        glGenBuffers     (1, &VBO);

        glBindVertexArray(cubeVAO);

        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
        glEnableVertexAttribArray(2);


        glGenVertexArrays(1, &lightCubeVAO);
        glBindVertexArray(lightCubeVAO);

        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
    }

    stbi_set_flip_vertically_on_load(true);

    // Shader lightingShader("Lighting");
    Shader lightingShader("LightingMaterialMaps");
    Shader lightSrcShader("LightSrc");
    Texture2D boxTex; {
        boxTex.filename = "container2.png";
        boxTex.id = WFileOps::LoadTexFromFs("./../Assets/Textures", boxTex.filename);
        boxTex.type = "diffuse";
    }
    Texture2D boxTexSpec; {
        boxTexSpec.filename = "container2_specular.png";
        boxTexSpec.id = WFileOps::LoadTexFromFs("./../Assets/Textures", boxTexSpec.filename);
        boxTexSpec.type = "specular";
    }

    // Model backpackModel = Model("./../Assets/Models/backpack/backpack.obj");

    cam = new Camera(glm::vec3(0.f, 0.f, 3.f), glm::vec3(0.f, 1.f, 0.f), 60.f, .1f, 3.f, 8.f, -90.f, .0f);

    glm::vec3 lightSrcPos(1.2f, 1.0f, 2.0f);
    glm::vec3 lightColor(1.f);
    glm::mat3 normalMatrix;

    lightingShader.Use();
    lightingShader.SetInt("material.diffuse", 0);
    lightingShader.SetInt("material.specular", 1);
    glEnable(GL_DEPTH_TEST);
    // glEnable(GL_CULL_FACE);
    // glCullFace(GL_BACK);
    // glFrontFace(GL_CCW);
    glUseProgram(0);

    glPolygonMode(GL_FRONT, GL_FILL);
    while(!glfwWindowShouldClose(window)) {
        double startTime = glfwGetTime();

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        ProcessInput(window);

        lightSrcPos.x = sin(startTime * 1.3f) * 2.f;
        lightSrcPos.y = lightSrcPos.x;
        lightSrcPos.z = cos(startTime * 1.3f) * 2.f;

        lightColor = glm::vec3(sin(startTime), cos(startTime), sin(startTime - .7f));
        if (lightColor.x < .5f && lightColor.y < .5f && lightColor.z < .5f) { lightColor = glm::vec3(1.f); }
        // lightColor = glm::vec3(1.f);

        glm::mat4 model(1.f);
        model = glm::translate(model, glm::vec3(0.f, 0.f, 0.f));
        model = glm::scale(    model, glm::vec3(1.f, 1.f, 1.f));
        normalMatrix = glm::mat3(glm::transpose(glm::inverse(model)));

        lightingShader.Use();

        lightingShader.SetFMatrix4("model", model);
        lightingShader.SetFMatrix4("projection", glm::perspective(glm::radians(cam->GetFOV()), windowWidth / windowHeight, .1f, 100.f));
        lightingShader.SetFMatrix4("view", cam->GetViewMatrix());
        lightingShader.SetFMatrix3("normalMatrix", normalMatrix);
        lightingShader.SetFVec3   ("viewPos", cam->GetPos());

        lightingShader.SetFVec3("light.pos", lightSrcPos);
        lightingShader.SetFVec3("light.ambient",  lightColor * glm::vec3(.2f));
        lightingShader.SetFVec3("light.diffuse",  lightColor * glm::vec3(.5f));
        lightingShader.SetFVec3("light.specular", 1.f,  1.f,  1.f);

        lightingShader.SetFVec3("material.ambient",    1.f,  .5f, .31f);
        lightingShader.SetFVec3("material.diffuse",    1.f,  .5f, .31f);
        lightingShader.SetFVec3("material.specular",    .5f, .5f, .5f);
        lightingShader.SetFloat("material.shininess", 32.f);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, boxTex.id);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, boxTexSpec.id);

        // backpackModel.Draw(lightingShader);
        // glDrawElements(GL_TRIANGLES, sizeof(indices) / sizeof(uint32_t), GL_UNSIGNED_INT, 0);
        glBindVertexArray(cubeVAO);
        glDrawArrays(GL_TRIANGLES, 0, 36);


        lightSrcShader.Use();
        model = glm::mat4(1.f);
        model = glm::translate(model, lightSrcPos);
        model = glm::scale(model, glm::vec3(.2f));
        normalMatrix = glm::mat3(glm::transpose(glm::inverse(model)));

        lightSrcShader.SetFMatrix4("model", model);
        lightSrcShader.SetFMatrix4("projection", glm::perspective(glm::radians(cam->GetFOV()), windowWidth / windowHeight, .1f, 100.f));
        lightSrcShader.SetFMatrix4("view", cam->GetViewMatrix());
        lightSrcShader.SetFVec3("viewPos", cam->GetPos());
        lightSrcShader.SetFVec3("lightColor", lightColor);
        // glDrawElements(GL_TRIANGLES, sizeof(indices) / sizeof(uint32_t), GL_UNSIGNED_INT, 0);

        glBindVertexArray(lightCubeVAO);
        glDrawArrays(GL_TRIANGLES, 0, 36);

        glUseProgram(0);
        glBindVertexArray(0);


        /* Stats */ {
            endTime = glfwGetTime();
            frameTime = endTime - startTime;
            frameTimeSum += frameTime;
            frameTimeCount++;

            deltaTime = endTime - lastFrame;
            lastFrame = endTime;

            frameCount++;
            fpsTimer += deltaTime;

            if (fpsTimer >= fpsUpdateInterval) {
                currentFps = frameCount / fpsTimer;
                averageFrameTime = (frameTimeSum / frameTimeCount) * 1000.f;
                WLogger::Log(std::format("FPS: {:.1f}, ~Frame Time: {:.3f}ms", currentFps, averageFrameTime));

                frameCount     = 0;
                fpsTimer       = 0.f;
                frameTimeSum   = 0.f;
                frameTimeCount = 0;
            }
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
}

void ProcessInput(GLFWwindow * window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true);
    }

    if (glfwGetKey(window, GLFW_KEY_TAB) == GLFW_PRESS) {
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    }
    else {
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    }

    bool isSprinting = glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS;

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        cam->ProcessKeyboard(isSprinting, CamMovementDir::FORWARD, deltaTime);
    }
    else if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        cam->ProcessKeyboard(isSprinting, CamMovementDir::BACKWARD, deltaTime);
    }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        cam->ProcessKeyboard(isSprinting, CamMovementDir::LEFT, deltaTime);
    }
    else if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        cam->ProcessKeyboard(isSprinting, CamMovementDir::RIGHT, deltaTime);
    }

    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
        cam->ProcessKeyboard(isSprinting, CamMovementDir::UP, deltaTime);
    }
    else if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
        cam->ProcessKeyboard(isSprinting, CamMovementDir::DOWN, deltaTime);
    }
}

void MouseCallback(GLFWwindow* window, double xPos, double yPos) {
    static bool firstMouse = true;
    if (firstMouse) {
        lastX = xPos;
        lastY = yPos;
        firstMouse = false;
        lastX = xPos;
        lastY = yPos;
        firstMouse = false;
    }

    float xOffset = xPos -  lastX;
    float yOffset = lastY - yPos;
    lastX = xPos;
    lastY = yPos;

    cam->ProcessMouse(xOffset, yOffset);
}

void ScrollCallback(GLFWwindow* window, double xOffset, double yOffset) {
    cam->ProcessMouseScroll(yOffset);
}
