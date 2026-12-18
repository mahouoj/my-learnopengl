#ifndef CAMERA_H
#define CAMERA_H
#include "transform.h"
#include "inputsystem.h"

#include <GLFW/glfw3.h> // key names

class Camera
{
public:
    Camera() {}
    Camera(float screen_width, float screen_height, float fov, float near, float far, glm::vec3 position)
        : m_screen_width(screen_width), m_screen_height(screen_height),
          m_fovy{fov}, m_near{near}, m_far{far},
          m_transform{position} {}
    const glm::vec3 getPosition() const
    {
        return m_transform.getPosition();
    }
    // get matrix
    glm::mat4x4 getProjectionMatrixPerspective() const
    {
        return glm::perspective(glm::radians(m_fovy), m_screen_width / m_screen_height, m_near, m_far);
    }
    glm::mat4x4 getViewMatrix() const
    {
        return m_transform.getInverseMatrix();
    }
    // setters
    void setScreenSize(float width, float height)
    {
        m_screen_width = width;
        m_screen_height = height;
    }
    void lookAt(const glm::vec3 &center)
    {
        m_look_center = center;
        m_transform.lookAt(center, m_world_up);

        // init euler angle
        // TODO: yaw +-90
        glm::vec3 eulerRads = glm::eulerAngles(m_transform.getRotation());
        glm::vec3 eulerDegs = glm::degrees(eulerRads);
        m_pitch = -eulerDegs.x;
        m_yaw = eulerDegs.y;
    }
    // move
    void tumble(float yaw_offset, float pitch_offset)
    {
        //     m_yaw += yaw_offset;
        //     m_pitch += pitch_offset;
        //     m_pitch = glm::clamp(m_pitch, -89.0f, 89.0f);

        //     float yaw = glm::radians(m_yaw);
        //     float pitch = glm::radians(m_pitch);

        glm::vec3 position = m_transform.getPosition();
        float distance = glm::length(m_look_center - position);
        // float distance_xz = distance * glm::cos(pitch);
        // position.x = m_look_center.x + distance_xz * glm::sin(yaw);
        // position.y = m_look_center.y + distance * glm::sin(pitch);
        // position.z = m_look_center.z + distance_xz * glm::cos(yaw);

        // m_transform.lookAt(position, m_look_center, m_world_up);

        glm::quat quat_yaw = glm::angleAxis(glm::radians(yaw_offset), glm::vec3(0.0f, 1.0f, 0.0f));
        glm::quat quat_pitch = glm::angleAxis(glm::radians(-pitch_offset), glm::vec3(1.0f, 0.0f, 0.0f));
        glm::quat rotation = quat_yaw * m_transform.getRotation() * quat_pitch;
        m_transform.setRotation(rotation);
        m_transform.setPosition(m_look_center + distance * m_transform.getForward());
    }
    void track(float right, float up)
    {
        glm::vec3 position = m_transform.getPosition();
        position += right * m_transform.getRight() + up * m_transform.getUp();
        m_transform.setPosition(position);
    }
    void dolly(float forward)
    {
        glm::vec3 position = m_transform.getPosition();
        position += forward * m_transform.getForward();
        m_transform.setPosition(position);
    }
    // control
    void processInput(float deltatime, const InputState &state)
    {
        if (state.mouse.pressed)
        {
            // mouse drag
            float drag_x = -state.mouse.offset_x / m_screen_width;
            float drag_y = state.mouse.offset_y / m_screen_height;
            switch (state.mouse.button)
            {
            case GLFW_MOUSE_BUTTON_LEFT:
            {
                tumble(drag_x * m_sensitivity_tumble, drag_y * m_sensitivity_tumble);
                break;
            }
            case GLFW_MOUSE_BUTTON_MIDDLE:
            {
                track(drag_x * m_sensitivity_track, drag_y * m_sensitivity_track);
                break;
            }
            }
        }
        else
        {
        }
    }

private:
    float m_screen_width{800};
    float m_screen_height{600};
    float m_fovy{60};
    float m_near{0.01}, m_far{1000};
    glm::vec3 m_world_up{0.0f, 1.0f, 0.0f};
    glm::vec3 m_look_center{0.0f};
    Transform m_transform{};
    float m_yaw{0};
    float m_pitch{0};
    // camear move
    float m_sensitivity_tumble{90.0};
    float m_sensitivity_track{2.0};
};
#endif // CAMERA_H