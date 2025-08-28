#include "CurveBase3f.h"

constexpr int field_width{ 8 };

std::ostream &operator<<(std::ostream &os, const Point3f &p)
{
    os << std::fixed << std::setprecision(2)
    << std::setw(field_width) << p.x << ' '
    << std::setw(field_width) << p.y << ' '
    << std::setw(field_width) << p.z;
    return os;
}
