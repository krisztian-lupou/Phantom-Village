#include "Camera.hpp"

namespace gps {

    //Camera constructor
    Camera::Camera(glm::vec3 cameraPosition, glm::vec3 cameraTarget, glm::vec3 cameraUp) {
        this->cameraPosition = cameraPosition;
        this->cameraTarget = cameraTarget;
        this->cameraUpDirection = cameraUp;
        this->cameraFrontDirection = glm::normalize(cameraTarget - cameraPosition);
        this->cameraRightDirection = glm::normalize(glm::cross(cameraFrontDirection, cameraUpDirection));
        
    }

    //return the view matrix, using the glm::lookAt() function
    glm::mat4 Camera::getViewMatrix() {
        return glm::lookAt(cameraPosition, cameraPosition + cameraFrontDirection, cameraUpDirection);
    }

    //update the camera internal parameters following a camera move event
    void Camera::move(MOVE_DIRECTION direction, float speed) {
        // Map boundaries
        const float MIN_X = -8.0f;
        const float MAX_X = 8.0f;
        const float MIN_Z = -7.0f;
        const float MAX_Z = 7.0f;
        const float MIN_Y = 0.25f;  
        const float MAX_Y = 5.0f;

        if (direction == MOVE_FORWARD)
            cameraPosition += speed * cameraFrontDirection;
        if (direction == MOVE_BACKWARD)
            cameraPosition -= speed * cameraFrontDirection;
        if (direction == MOVE_LEFT)
            cameraPosition -= speed * cameraRightDirection;
        if (direction == MOVE_RIGHT)
            cameraPosition += speed * cameraRightDirection;

        if (cameraPosition.x < MIN_X) cameraPosition.x = MIN_X;
        if (cameraPosition.x > MAX_X) cameraPosition.x = MAX_X;
        if (cameraPosition.y < MIN_Y) cameraPosition.y = MIN_Y;
        if (cameraPosition.y > MAX_Y) cameraPosition.y = MAX_Y;
        if (cameraPosition.z < MIN_Z) cameraPosition.z = MIN_Z;
        if (cameraPosition.z > MAX_Z) cameraPosition.z = MAX_Z;
    }

    //update the camera internal parameters following a camera rotate event
    //yaw - camera rotation around the y axis
    //pitch - camera rotation around the x axis
    void Camera::rotate(float pitch, float yaw) {
        static float currentYaw = -90.0f;  // Default facing forward
        static float currentPitch = 0.0f;

        currentYaw += yaw;
        currentPitch += pitch;

        // Constrain pitch to prevent flipping
        if (currentPitch > 89.0f)
            currentPitch = 89.0f;
        if (currentPitch < -89.0f)
            currentPitch = -89.0f;

        // Update camera front vector
        glm::vec3 front;
        front.x = cos(glm::radians(currentYaw)) * cos(glm::radians(currentPitch));
        front.y = sin(glm::radians(currentPitch));
        front.z = sin(glm::radians(currentYaw)) * cos(glm::radians(currentPitch));
        cameraFrontDirection = glm::normalize(front);

        // Recalculate right direction
        cameraRightDirection = glm::normalize(glm::cross(cameraFrontDirection, cameraUpDirection));
    }
}
