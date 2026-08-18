#include "common/Signals.hpp"

#include <cmath>

#include <iostream>
#include <numeric>

namespace {

double
getSignalMean(const InputSignal signal)
{
    const double mean = std::accumulate(std::cbegin(signal), std::cend(signal), 0.0);
    return mean / static_cast<double>(signal.size());
}

double
getSignalVar(const InputSignal signal, const double mean)
{
    double var{};
    for (const double value : signal) {
        var += std::pow(value - mean, 2);
    }
    var /= static_cast<double>(signal.size()) - 1.0;
    return var;
}

double
getSignalStd(const double var)
{
    return std::sqrt(var);
}

}

int
main()
{
    const double mean = getSignalMean(get1kHzAnd15kHzSignal());
    const double var = getSignalVar(get1kHzAnd15kHzSignal(), mean);
    const double std = getSignalStd(var);
    std::cout << "Mean = " << mean << std::endl;
    std::cout << "Var  = " << var << std::endl;
    std::cout << "Std  = " << std << std::endl;
    return EXIT_SUCCESS;
}
