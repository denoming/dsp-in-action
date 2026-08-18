#include "common/Utility.hpp"

template<>
std::vector<double>
linspace(double start, double end, size_t num);
template<>
std::vector<float>
linspace(float start, float end, size_t num);
