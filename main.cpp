#include "CurveFactory3f.h"

using curve_ptr = CurveFactory3f::curve_ptr;

constexpr size_t num_curves_default { 100 };
constexpr float  test_value 		{PI / 4.0F};

auto sort_fn {[](curve_ptr& first, curve_ptr& second){
	auto first_circle 	{ dynamic_cast<Circle3f*>(first.get()) };
	auto second_circle 	{ dynamic_cast<Circle3f*>(second.get()) };

	if((first_circle != nullptr) && (second_circle != nullptr))
		return first_circle->get_radius() < second_circle->get_radius();
	return false;
}};

auto sum_fn {[](float acc, curve_ptr& curve){
	auto circle	{ dynamic_cast<Circle3f*>(curve.get()) };
	if(circle != nullptr)
		return acc + circle->get_radius();
	return acc;
}};

int main()
{
	//Filling the curve vector
	std::vector<curve_ptr> curves_first{ CurveFactory3f::create_random_curves3f_from_num(num_curves_default) };
	//Print vector curves
	std::cout << "First vector" << '\n';
	for( auto& curve : curves_first)
	{
		auto point {(*curve).get_point_by_parameter(test_value)};
		auto derivative {(*curve).get_derivative_vector_by_parameter(test_value)};
		std::cout << std::setw(7) << (*curve).get_curve_name() << std::setw(7) << "Point:" << point << std::setw(15) << "Derivative:" << derivative << '\n';
	}
	//Filling the circle vector
	std::vector<curve_ptr> curves_second(curves_first.size());
	auto it { std::copy_if( curves_first.begin(), curves_first.end(), curves_second.begin(),
		[](curve_ptr& curve){ return (*curve).get_curve_type() == Curve3fType::Circle; } ) };
	curves_second.resize(std::distance(curves_second.begin(),it));
	//Sort the circle vector
	std::sort(curves_second.begin(), curves_second.end(), sort_fn);
	//Calculating the sum of radii
	double sum = 0.0;
    #pragma omp parallel for reduction(+:sum)
    for (int i = 0; i < static_cast<int>(curves_second.size()); ++i) {
		auto circle{ dynamic_cast<Circle3f*>(curves_second[i].get()) };
		if(circle != nullptr)
        	sum += circle->get_radius();
    }
	std::cout << "Sum of radii: " << sum << '\n';
	return 0;
}