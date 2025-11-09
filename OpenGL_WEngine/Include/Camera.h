#ifndef CAMERA_H
#define CAMERA_H

#include <glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <string>
#include <format>

#include <WLogger.h>

enum CamMovementDir {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT,
    UP,
    DOWN
};

class Camera {
public:
    Camera(const glm::vec3& startPos, const glm::vec3& worldUp, float FOV, const float mouseSensivity, const float movementSpeed, const float sprintSpeed, const float startYaw, const float startPitch);

    glm::mat4 GetViewMatrix() const;
    float GetFOV() const ;
    glm::vec3 GetPos() const ;

    void ProcessKeyboard(const bool isSprinting, const CamMovementDir moveDir, const float deltaTime);
    void ProcessMouse(const float x, const float y);
    void ProcessMouseScroll(const float scrollAmount);

private:
    glm::vec3 pos;
    glm::vec3 WORLD_UP;
    glm::vec3 front;
    glm::vec3 right, up;

    float yaw, pitch;

    float FOV;
    float MOUSE_SENSIVITY, MOVEMENT_SPEED, SPRINT_SPEED;

    void UpdateCamVecs();
};

#endif
