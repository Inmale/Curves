#include "Circle3f.h"

Circle3fParameters::Circle3fParameters(float radius, const Point3f &position)
    : m_center_position(position)
{
    if(radius > 0.0F)
        m_radius = radius;
}

Point3f Circle3f::get_point_by_parameter(float t) const
{
    float x { m_center_position.x + (m_radius * cosf(t)) };
    float y { m_center_position.y + (m_radius * sinf(t)) };
    return Point3f(x, y);
}

Point3f Circle3f::get_derivative_vector_by_parameter(float t) const
{
    float x { m_radius * (-sinf(t)) };
    float y { m_radius *   cosf(t)  };
    return Point3f(x, y);
}

Circle3f::Circle3f(float radius, const Point3f &position)
    : m_center_position(position)
{
    if(radius > 0.0F)
        m_radius = radius;
}