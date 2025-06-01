#ifndef INPUTSYSTEM_H
#define INPUTSYSTEM_H

#include <GLFW/glfw3.h>
#include <vector>

struct MouseState
{
    int button{0};
    bool pressed{false};
    float press_pos_x{0};
    float press_pos_y{0};
    float curr_pos_x{0};
    float curr_pos_y{0};
    float offset_x{0};
    float offset_y{0};
};

struct ScrollState
{
    float offset_x;
    float offset_y;
};

struct InputState
{
    MouseState mouse;
    ScrollState scroll;
};

class InputSystem
{
public:
    enum class Command : unsigned int
    {
        Forward = 1 << 0,  // W
        Backward = 1 << 1, // S
        Left = 1 << 2,     // A
        Right = 1 << 3,    // D
    };
    // called each frame
    void tickClear()
    {
        m_state.mouse.offset_x = 0;
        m_state.mouse.offset_y = 0;
    }
    // callbacks
    void onKey(int key, int action)
    {
        // update key status
        switch (key)
        {
        case GLFW_KEY_W:
        {
            updatePressState(Command::Forward, action);
            break;
        }
        case GLFW_KEY_S:
        {
            updatePressState(Command::Backward, action);
            break;
        }
        case GLFW_KEY_A:
        {
            updatePressState(Command::Left, action);
            break;
        }
        case GLFW_KEY_D:
        {
            updatePressState(Command::Right, action);
            break;
        }
        }
    }
    void onMouseButton(int button, int action, int mods, float xpos, float ypos)
    {
        // drag state
        if (action == GLFW_PRESS)
        {
            // first pressed button, ignore others until release
            if (!m_state.mouse.pressed)
            {
                m_state.mouse.pressed = true;
                m_state.mouse.button = button;
                // update cursor pos(?)
                m_state.mouse.press_pos_x = xpos;
                m_state.mouse.press_pos_y = ypos;
                onCursorPos(xpos, ypos);
            }
        }
        else if (action == GLFW_RELEASE)
        {
            if (button == m_state.mouse.button)
            {
                m_state.mouse.pressed = false;
            }
        }
    }
    void onCursorPos(float xpos, float ypos)
    {
        if (!m_cursor_inititalized)
        {
            m_cursor_inititalized = true;
            m_state.mouse.curr_pos_x = xpos;
            m_state.mouse.curr_pos_y = ypos;
        }
        m_state.mouse.offset_x = xpos - m_state.mouse.curr_pos_x;
        m_state.mouse.offset_y = ypos - m_state.mouse.curr_pos_y;
        m_state.mouse.curr_pos_x = xpos;
        m_state.mouse.curr_pos_y = ypos;
    }
    void onScroll(float xoffset, float yoffset)
    {
        m_state.scroll.offset_x = xoffset;
        m_state.scroll.offset_y = yoffset;
    }

    // getters
    float getMoveForward()
    {
        float move = 0.0f;
        if (m_command & (unsigned int)Command::Forward)
        {
            move += 1.0f;
        }
        if (m_command & (unsigned int)Command::Backward)
        {
            move -= 1.0f;
        }
        return move;
    }
    float getMoveRight()
    {
        float move = 0.0f;
        if (m_command & (unsigned int)Command::Right)
        {
            move += 1.0f;
        }
        if (m_command & (unsigned int)Command::Left)
        {
            move -= 1.0f;
        }
        return move;
    }
    const InputState &getInputState() const
    {
        return m_state;
    }

private:
    GLFWwindow *m_window; // glfw window pointer
    InputState m_state;
    // key
    unsigned int m_command{0};
    // mouse move
    bool m_cursor_inititalized{false};

    // update util
    void updatePressState(Command input, int action)
    {
        switch (action)
        {
        case GLFW_PRESS:
        {
            m_command |= (unsigned int)input;
            break;
        }
        case GLFW_RELEASE:
        {
            m_command = m_command & (~(unsigned int)input);
            break;
        }
        }
    }
};

#endif // INPUTSYSTEM_H