#pragma once
#include "CurveBase3f.h"

struct Ellipse3fParameters : public Curve3fParametersBase
{
    float       m_radius_x          { PI };
    float       m_radius_y          { PI };
    Point3f     m_center_position;

    Ellipse3fParameters(float radius_x, float radius_y, const Point3f& position = Point3f());
    Ellipse3fParameters(){}
    virtual ~Ellipse3fParameters(){}
};

class CURVESLIB_API Ellipse3f : public CurveBase3f
{
    float       m_radius_x          { PI };
    float       m_radius_y          { PI };
    Point3f     m_center_position;
public:
    virtual Point3f     get_point_by_parameter(float t) const override;
    virtual Point3f     get_derivative_vector_by_parameter(float t) const override;
    virtual Curve3fType get_curve_type() const override { return Curve3fType::Ellipse; }
    virtual std::string get_curve_name() const override { return std::string{"Ellipse"}; }

    Ellipse3f(){}
    Ellipse3f(const Ellipse3fParameters& parameters)
        : m_radius_x(parameters.m_radius_x), m_radius_y(parameters.m_radius_y), m_center_position(parameters.m_center_position){}
    explicit Ellipse3f(float radius_x, float radius_y, const Point3f& position = Point3f());
    virtual ~Ellipse3f(){}
};