#pragma once
#include "CurveBase3f.h"

struct Helix3fParameters : public Curve3fParametersBase
{
    float           m_radius        { PI };
    float           m_step          { PI };
    Point3f         m_bias;

    Helix3fParameters(float radius, float step, const Point3f& bias = Point3f());
    Helix3fParameters(){}
    virtual ~Helix3fParameters(){}
};

class CURVESLIB_API Helix3f : public CurveBase3f
{
    float           m_radius        { PI };
    float           m_step          { PI };
    Point3f         m_bias;
public:
    virtual Point3f     get_point_by_parameter(float t) const override;
    virtual Point3f     get_derivative_vector_by_parameter(float t) const override;
    virtual Curve3fType get_curve_type() const override { return Curve3fType::Helix; }
    virtual std::string get_curve_name() const override { return std::string{"Helix"}; }

    Helix3f(){}
    Helix3f(const Helix3fParameters& parameters)
        : m_radius(parameters.m_radius), m_step(parameters.m_step), m_bias(parameters.m_bias){}
    explicit Helix3f(float radius, float step, const Point3f& bias = Point3f());
    virtual ~Helix3f(){}
};