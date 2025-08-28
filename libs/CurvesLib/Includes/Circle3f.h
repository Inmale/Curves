#pragma once
#include "CurveBase3f.h"

struct Circle3fParameters : public Curve3fParametersBase
{
    float       m_radius              { PI };
    Point3f     m_center_position;

    Circle3fParameters(float radius, const Point3f& position);
    Circle3fParameters(){}
    virtual ~Circle3fParameters(){}
};

class CURVESLIB_API Circle3f : public CurveBase3f
{
    float       m_radius            { PI };
    Point3f     m_center_position;
public:
    virtual Point3f     get_point_by_parameter(float t) const override;
    virtual Point3f     get_derivative_vector_by_parameter(float t) const override;
    virtual Curve3fType get_curve_type() const override { return Curve3fType::Circle; }
    virtual std::string get_curve_name() const override { return std::string{"Circle"}; }

    float get_radius() const { return m_radius; }

    Circle3f(){};
    inline explicit Circle3f(const Circle3fParameters& parameters)
        : m_radius(parameters.m_radius), m_center_position(parameters.m_center_position){}
    explicit Circle3f(float radius, const Point3f& position = Point3f());
    virtual ~Circle3f(){}
};