#include "Helix3f.h"

Helix3fParameters::Helix3fParameters(float radius, float step, const Point3f &bias)
{
    if(radius > 0.0F)
        m_radius = radius;
}

Point3f Helix3f::get_point_by_parameter(float t) const
{
    float x { m_bias.x +  (m_radius * cosf(t))    };
    float y { m_bias.y +  (m_radius * sinf(t))    };
    float z { m_bias.z + ((m_step  / (PI*2)) * t) };
    return Point3f(x, y, z);
}

Point3f Helix3f::get_derivative_vector_by_parameter(float t) const
{
    float x { m_radius * (-sinf(t)) };
    float y { m_radius *   cosf(t)  };
    float z { m_step   /  (PI*2)    }; 
    return Point3f(x, y, z);
}

Helix3f::Helix3f(float radius, float step, const Point3f &bias)
    : m_step(step), m_bias(bias)
{
    if(radius > 0.0F)
        m_radius = radius;
}