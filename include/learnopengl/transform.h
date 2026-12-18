#ifndef TRANSFORM_H
#define TRANSFORM_H

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

class Transform
{
public:
    Transform() {}
    Transform(const glm::vec3 position) : m_position(position)
    {
        updateMatrix();
    }

    // getters
    glm::vec3 getPosition() const
    {
        return m_position;
    }
    glm::quat getRotation() const
    {
        return m_rotation;
    }
    // get matrix
    glm::mat4x4 getMatrix() const
    {
        return m_mat;
    }
    glm::mat4x4 getInverseMatrix() const
    {
        // TODO: stupid
        return glm::inverse(m_mat);
    }
    // get axis
    glm::vec3 getRight() const
    {
        return glm::normalize(glm::vec3(m_mat[0]));
    }
    glm::vec3 getUp() const
    {
        return glm::normalize(glm::vec3(m_mat[1]));
    }
    glm::vec3 getForward() const
    {
        return glm::normalize(glm::vec3(m_mat[2]));
    }

    // setters
    void setPosition(const glm::vec3 &position)
    {
        m_position = position;
        updateMatrix();
    }
    void setRotation(const glm::quat &rotation)
    {
        m_rotation = rotation;
        updateMatrix();
    }
    void setPositionRotation(const glm::vec3 &position, const glm::quat &rotation)
    {
        m_position = position;
        m_rotation = rotation;
        updateMatrix();
    }
    bool lookAt(const glm::vec3 &center, const glm::vec3 up)
    {
        // safe wrapper for glm::quatLookAt
        glm::vec3 to_center = center - m_position;
        float to_center_length = glm::length(to_center);
        if (to_center_length < 1e-4f)
        {
            // position == center
            return false;
        }

        // normalize
        to_center = to_center / to_center_length;
        if (glm::abs(glm::dot(to_center, up)) > 1.0f - 1e-4f)
        {
            // direction == up
            // TODO: alternative up
            return false;
        }

        m_rotation = glm::quatLookAt(to_center, up);
        updateMatrix();
    }

    // look at, also updates position
    bool lookAt(const glm::vec3 &position, const glm::vec3 &center, const glm::vec3 up)
    {
        m_position = position;
        bool rotation_updated = lookAt(center, up);
        if (!rotation_updated)
        {
            // update position
            updateMatrix();
        }
        return rotation_updated;
    }

private:
    glm::vec3 m_position{0.0f};
    glm::vec3 m_scale{1.0f};
    glm::quat m_rotation{glm::vec3{0.0f, 0.0f, 0.0f}};
    // computed
    glm::mat4x4 m_mat{1.0f};

    void updateMatrix()
    {
        // TODO: stupid
        m_mat = glm::mat4(1.0f);
        m_mat = glm::translate(m_mat, m_position);
        m_mat = glm::scale(m_mat, m_scale);
        m_mat = glm::rotate(m_mat, glm::angle(m_rotation), glm::axis(m_rotation));
    }
};
#endif // TRANSFORM_H