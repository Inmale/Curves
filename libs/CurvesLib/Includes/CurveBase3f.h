#pragma once
#include "pch.h"

#ifdef _WIN32
  #ifdef CURVESLIB_EXPORTS
    #define CURVESLIB_API __declspec(dllexport)
  #else
    #define CURVESLIB_API __declspec(dllimport)
  #endif
#else
  #define CURVESLIB_API
#endif

constexpr float PI = 3.141592F;

enum class CURVESLIB_API Curve3fType
{
    Circle,
    Ellipse,
    Helix
};

struct Curve3fParametersBase
{
    Curve3fParametersBase(){}
    virtual ~Curve3fParametersBase(){}
};

struct CURVESLIB_API Point3f
{
    float x{ 0.0F };
    float y{ 0.0F };
    float z{ 0.0F };

    Point3f(){}
    Point3f(float _x, float _y, float _z = 0.0F) : x(_x), y(_y), z(_z) {}
};

class CURVESLIB_API CurveBase3f
{
public:
    virtual Point3f get_point_by_parameter(float t) const = 0;
    virtual Point3f get_derivative_vector_by_parameter(float t) const = 0;
    virtual Curve3fType get_curve_type() const = 0;
    virtual std::string get_curve_name() const = 0;

    virtual ~CurveBase3f() = default;
};

CURVESLIB_API std::ostream& operator<<(std::ostream& os, const Point3f& p);