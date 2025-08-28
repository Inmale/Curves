#pragma once
#include "Circle3f.h"
#include "Ellipse3f.h"
#include "Helix3f.h"

class CURVESLIB_API CurveFactory3f
{
public:
    using curve_ptr                 = std::shared_ptr<CurveBase3f>;
    using creater_ptr               = curve_ptr (*)(Curve3fParametersBase *);
    using curves_map                = std::map<Curve3fType, creater_ptr>;

    static std::vector<curve_ptr>   create_random_curves3f_from_num(size_t num);
    static curve_ptr                create_random_curve3f();
    static curve_ptr                create_curve3f(Curve3fType class_type, Curve3fParametersBase *parameters = nullptr);
private:
    static Curve3fType              get_random_curve3f_type();

    static Circle3fParameters       get_random_circle3f_parameters();
    static Ellipse3fParameters      get_random_ellipse3f_parameters();
    static Helix3fParameters        get_random_helix3f_parameters();

    static int                      get_int_distribution();
    static float                    get_float_distribution();
    static float                    get_positive_float_distribution();
    static std::mt19937&            get_rn_generator();

    static curves_map&              get_curve_creators();
    static curves_map               init_curve_creators();

    static curve_ptr                create_circle3f(Curve3fParametersBase  *circle_parameters = nullptr);
    static curve_ptr                create_ellipse3f(Curve3fParametersBase *ellipse_parameters = nullptr);
    static curve_ptr                create_helix3f(Curve3fParametersBase   *helix_parameters = nullptr);
};