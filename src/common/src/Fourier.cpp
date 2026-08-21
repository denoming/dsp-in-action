#include "common/Fourier.hpp"

#include <gsl-lite/gsl-lite.hpp>

#include <cmath>
#include <vector>

constexpr double PI2X = 2 * M_PI;

namespace gsl = gsl_lite;

void
dft(const InputSignal signal, OutputSignal reX, OutputSignal imX)
{
    for (gsl::index j = 0; j < gsl::narrow<gsl::index>(signal.size() / 2); ++j) {
        reX[j] = 0;
        imX[j] = 0;
    }

    for (gsl::index k = 0; k < gsl::narrow<gsl::index>(signal.size() / 2); ++k) {
        for (gsl::index i = 0; i < gsl::narrow<gsl::index>(signal.size()); ++i) {
            const auto arg = PI2X * static_cast<double>(k * i) / static_cast<double>(signal.size());
            reX[k] += signal[i] * std::cos(arg);
            imX[k] -= signal[i] * std::sin(arg);
        }
    }
}

void
idft(const InputSignal reX, const InputSignal imX, OutputSignal output)
{
    gsl_Assert(reX.size() == imX.size());
    gsl_Assert(output.size() == 2 * reX.size());

    const size_t ySize{output.size()};
    const size_t xSize{reX.size()};

    // Normalize input
    std::vector<double> reXn(ySize);
    std::vector<double> imXn(ySize);
    const double Norm = 1.0 / gsl::narrow_cast<double>(reX.size());
    for (gsl::index k = 0; k < gsl::narrow<gsl::index>(reX.size()); ++k) {
        reXn[k] = +reX[k] * Norm;
        imXn[k] = -imX[k] * Norm;
    }
    reXn[0] /= +2;
    imXn[0] /= -2;

    // Zero output
    std::ranges::fill(output, 0);

    // Calculate output from reX and imX
    for (gsl::index k = 0; k < xSize; ++k) {
        for (gsl::index i = 0; i < ySize; ++i) {
            const auto arg = PI2X * static_cast<double>(k * i) / static_cast<double>(ySize);
            output[i] += reXn[k] * std::cos(arg);
            output[i] += imXn[k] * std::sin(arg);
        }
    }
}

void
cdft(const InputSignal timeReX,
     const InputSignal timeImX,
     OutputSignal freqReX,
     OutputSignal freqImX)
{
    const size_t N = timeReX.size();
    for (gsl::index k = 0; k < gsl::narrow<gsl::index>(N); ++k) {
        double reAcc{};
        double imAcc{};
        for (gsl::index n = 0; n < gsl::narrow<gsl::index>(N); ++n) {
            const double angle = PI2X * static_cast<double>(k * n) / static_cast<double>(N);
            const double SR = std::cos(angle);
            const double SI = std::sin(angle);
            reAcc += timeReX[n] * SR + timeImX[n] * SI;
            imAcc += timeImX[n] * SR - timeReX[n] * SI;
        }
        freqReX[k] = reAcc;
        freqImX[k] = imAcc;
    }
}

void
getMag(const InputSignal reX, const InputSignal imX, OutputSignal output)
{
    gsl_Assert(reX.size() == imX.size());
    gsl_Assert(output.size() >= imX.size());

    for (gsl::index k = 0; k < gsl::narrow<gsl::index>(reX.size()); ++k) {
        output[k] = std::sqrt(reX[k] * reX[k] + imX[k] * imX[k]);
    }
}
