#include "Ellipse3f.h"

Ellipse3fParameters::Ellipse3fParameters(float radius_x, float radius_y, const Point3f& position)
    : m_center_position(position)
{
    if(radius_x > 0.0F)
        m_radius_x = radius_x;
    if(radius_y > 0.0F)
        m_radius_y = radius_y;
}

Point3f Ellipse3f::get_point_by_parameter(float t) const
{
    float x { m_center_position.x + (m_radius_x * cosf(t)) };
    float y { m_center_position.y + (m_radius_y * sinf(t)) };
    return Point3f(x, y);
}

Point3f Ellipse3f::get_derivative_vector_by_parameter(float t) const
{
    float x { m_radius_x * (-sinf(t)) };
    float y { m_radius_y *   cosf(t)  };
    return Point3f(x, y);
}

Ellipse3f::Ellipse3f(float radius_x, float radius_y, const Point3f &position)
    : m_center_position(position)
{
    if(radius_x > 0.0F)
        m_radius_x = radius_x;
    if(radius_y > 0.0F)
        m_radius_y = radius_y;
}