#include "Camera.h"

Camera::Camera(const glm::vec3& startPos, const glm::vec3& worldUp, float FOV, const float mouseSensivity, const float movementSpeed, const float sprintSpeed, const float startYaw, const float startPitch) {
    this->pos      = startPos;
    this->front    = glm::vec3(0.f, 0.f, -1.f);
    this->WORLD_UP = worldUp;

    this->yaw   = startYaw;
    this->pitch = startPitch;

    this->FOV = FOV;
    this->MOUSE_SENSIVITY = mouseSensivity;
    this->MOVEMENT_SPEED  = movementSpeed;
    this->SPRINT_SPEED    = sprintSpeed;

    this->UpdateCamVecs();
}

glm::mat4 Camera::GetViewMatrix() const {
    return glm::lookAt(
        this->pos,
        this->pos + this->front,
        this->up
    );
}

float Camera::GetFOV() const {
    return this->FOV;
}

glm::vec3 Camera::GetPos() const {
    return this->pos;
}

void Camera::ProcessKeyboard(const bool isSprinting, const CamMovementDir moveDir, const float deltaTime) {
    float velocity = (isSprinting ? this->SPRINT_SPEED : this->MOVEMENT_SPEED) * deltaTime;

    if (moveDir ==      CamMovementDir::FORWARD)  { this->pos += this->front * velocity; }
    else if (moveDir == CamMovementDir::BACKWARD) { this->pos -= this->front * velocity; }
    else if (moveDir == CamMovementDir::LEFT)     { this->pos -= this->right * velocity; }
    else if (moveDir == CamMovementDir::RIGHT)    { this->pos += this->right * velocity; }

    else if (moveDir == CamMovementDir::UP)   { this->pos.y += this->MOVEMENT_SPEED * deltaTime; }
    else if (moveDir == CamMovementDir::DOWN) { this->pos.y -= this->MOVEMENT_SPEED * deltaTime; }
}

void Camera::ProcessMouse(const float x, const float y) {
    this->yaw   += x * this->MOUSE_SENSIVITY;
    this->pitch += y * this->MOUSE_SENSIVITY;
    if      (this->pitch >  89.0f) { this->pitch =  89.0f; }
    else if (this->pitch < -89.0f) { this->pitch = -89.0f; }

    this->UpdateCamVecs();
}

void Camera::ProcessMouseScroll(const float scrollAmount) {
    this->FOV -= (float)scrollAmount;

    if      (FOV <  1.f) { FOV =  1.f; }
    else if (FOV > 60.f) { FOV = 60.f; }
}

void Camera::UpdateCamVecs() {
    glm::vec3 newFront(
        cos(glm::radians(this->yaw)) * cos(glm::radians(this->pitch)),
        sin(glm::radians(this->pitch)),
        sin(glm::radians(this->yaw)) * cos(glm::radians(this->pitch))
    );

    this->front = glm::normalize(newFront);

    this->right = glm::normalize(glm::cross(this->front, this->WORLD_UP));
    this->up    = glm::normalize(glm::cross(this->right, this->front));
}
