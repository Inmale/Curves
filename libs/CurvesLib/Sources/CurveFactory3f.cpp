#include "CurveFactory3f.h"

std::vector<typename CurveFactory3f::curve_ptr> CurveFactory3f::create_random_curves3f_from_num(size_t num)
{
    std::vector<curve_ptr> curves;
    for(size_t index = 0; index < num; ++index)
        curves.push_back(create_random_curve3f());
    return curves;
}

typename CurveFactory3f::curve_ptr CurveFactory3f::create_random_curve3f()
{
    auto curve { get_random_curve3f_type() };
    switch (curve)
    {
    case Curve3fType::Circle:
        return create_curve3f(curve, &get_random_circle3f_parameters());
    case Curve3fType::Ellipse:
        return create_curve3f(curve, &get_random_ellipse3f_parameters());
    case Curve3fType::Helix:
        return create_curve3f(curve, &get_random_helix3f_parameters());
    default:
    return curve_ptr();
    }
}

typename CurveFactory3f::curve_ptr CurveFactory3f::create_curve3f(Curve3fType class_type, Curve3fParametersBase *parameters)
{
    auto creators { get_curve_creators() };
    auto finded_creator { creators.find(class_type) };
    if(finded_creator != creators.end())
        return (*finded_creator).second(parameters);
    return curve_ptr();
}

Curve3fType CurveFactory3f::get_random_curve3f_type()
{
    auto creators_size { get_curve_creators().size() };
    auto random_value {get_int_distribution()};
    return static_cast<Curve3fType>(random_value);
}

Circle3fParameters CurveFactory3f::get_random_circle3f_parameters()
{
    Circle3fParameters parameters;
    parameters.m_radius = get_positive_float_distribution();
    parameters.m_center_position = Point3f(get_float_distribution(), get_float_distribution());
    return parameters;
}

Ellipse3fParameters CurveFactory3f::get_random_ellipse3f_parameters()
{
    Ellipse3fParameters parameters;
    parameters.m_radius_x = get_positive_float_distribution();
    parameters.m_radius_y = get_positive_float_distribution();

    parameters.m_center_position = Point3f(get_float_distribution(), get_float_distribution());;
    return parameters;
}

Helix3fParameters CurveFactory3f::get_random_helix3f_parameters()
{
    Helix3fParameters parameters;
    parameters.m_radius = get_positive_float_distribution();
    parameters.m_step = get_float_distribution();

    parameters.m_bias = Point3f(get_float_distribution(), get_float_distribution(), get_float_distribution());
    return parameters;
}

int CurveFactory3f::get_int_distribution()
{
    static std::uniform_int_distribution<int> int_dist(0, (int)(get_curve_creators().size() - 1));
    return int_dist(get_rn_generator());
}

float CurveFactory3f::get_float_distribution()
{
    static std::uniform_real_distribution<float> float_dist(-1000.0F, 1000.0F);
    return float_dist(get_rn_generator());
}

float CurveFactory3f::get_positive_float_distribution()
{
    static std::uniform_real_distribution<float> float_dist(0.1F, 1000.0F);
    return float_dist(get_rn_generator());
}

std::mt19937 &CurveFactory3f::get_rn_generator()
{
    static std::random_device rd;
    static std::mt19937 gen(rd());
    return gen;
}

typename CurveFactory3f::curves_map &CurveFactory3f::get_curve_creators()
{
    static curves_map curves_map = init_curve_creators();
    return curves_map;
}

typename CurveFactory3f::curves_map CurveFactory3f::init_curve_creators()
{
    curves_map curves_map;
    curves_map.insert({Curve3fType::Circle,     &create_circle3f});
    curves_map.insert({Curve3fType::Ellipse,    &create_ellipse3f});
    curves_map.insert({Curve3fType::Helix,      &create_helix3f});
    return curves_map;
}

typename CurveFactory3f::curve_ptr CurveFactory3f::create_circle3f(Curve3fParametersBase *circle_parameters)
{
    if(circle_parameters != nullptr)
    {
        auto parameters_ptr {dynamic_cast<Circle3fParameters*>(circle_parameters)};
        if(parameters_ptr != nullptr)
            return std::make_shared<Circle3f>(*parameters_ptr);
    }
    return std::make_shared<Circle3f>();
}

typename CurveFactory3f::curve_ptr CurveFactory3f::create_ellipse3f(Curve3fParametersBase *ellipse_parameters)
{
    if(ellipse_parameters != nullptr)
    {
        auto parameters_ptr {dynamic_cast<Ellipse3fParameters*>(ellipse_parameters)};
        if(parameters_ptr != nullptr)
            return std::make_shared<Ellipse3f>(*parameters_ptr);
    }
    return std::make_shared<Ellipse3f>();
}

typename CurveFactory3f::curve_ptr CurveFactory3f::create_helix3f(Curve3fParametersBase *helix_parameters)
{
    if(helix_parameters != nullptr)
    {
        auto parameters_ptr {dynamic_cast<Helix3fParameters*>(helix_parameters)};
        if(parameters_ptr != nullptr)
            return std::make_shared<Helix3f>(*parameters_ptr);
    }
    return std::make_shared<Helix3f>();
}
