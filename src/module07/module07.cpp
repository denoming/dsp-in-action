#include "common/Plot.hpp"
#include "common/Utility.hpp"
#include "common/Types.hpp"
#include "common/Signals.hpp"

#include <gsl-lite/gsl-lite.hpp>

#include <cmath>

namespace gsl = gsl_lite;

constexpr double TwoPi = 2 * M_PI;

/**
 * Apply windowed-sinc low-pass filter using Hamming window
 *
 * Cut-off frequency is normalized and must be between 0 and 0.5.
 * Where 0.5 represents the Nyquist frequency (the half of sampling frequency).
 * For example: 10kHz is 0.2 because (10/24) x 0.5 = 0.2
 *
 *
 * @param input The input signal
 * @param output The output signal
 * @param kernel The filter kernel
 * @param cutOffFreq The normalized cut-off frequency (between 0 and 0.5)
 */
static void
lowPassWindowedSincFilter(const InputSignal input,
                          OutputSignal output,
                          OutputSignal kernel,
                          const double cutOffFreq)
{
    const size_t N = kernel.size();
    gsl_Assert(N > 0 and N % 2 != 0);

    // 1. Calculate low-pass kernel with Hamming window
    double kernelSum{};
    const auto M = static_cast<double>(N - 1);
    for (size_t n = 0; n < N; ++n) {
        double sincValue{};
        if (const double d0 = static_cast<double>(n) - M/2.0; std::abs(d0) < DBL_EPSILON) {
            sincValue = 2.0 * cutOffFreq;
        } else {
            sincValue = std::sin(TwoPi * cutOffFreq * d0) / (M_PI * d0);
        }
        const double window = 0.54 - 0.46 * std::cos(TwoPi * static_cast<double>(n) / M);
        kernel[n] = sincValue * window;
        kernelSum += kernel[n];
    }

    // 2. Normalize kernel for unity gain
    for (auto& k : kernel) {
        k /= kernelSum;
    }

    // 3. Calculate low-pass kernel
    for (size_t j = 0; j < output.size(); ++j) {
        output[j] = 0.0;
        const size_t maxI = std::min(N, j + 1);
        for (size_t i = 0; i < maxI; ++i) {
            output[j] += input[j - i] * kernel[i];
        }
    }
}

int
main()
{
    constexpr size_t kernelLen = 29;
    const size_t inputLen = get1kHzAnd15kHzSignal().size();
    const size_t outputLen = inputLen - kernelLen;

    std::vector<double> output(outputLen);
    std::vector<double> kernel(kernelLen);

    lowPassWindowedSincFilter(get1kHzAnd15kHzSignal(), output, kernel, 0.2);

    const auto t0 = linspace<double>(0, gsl::narrow<double>(inputLen) - 1, inputLen);
    const auto t1 = linspace<double>(0, gsl::narrow<double>(outputLen) - 1, outputLen);
    const auto t2 = linspace<double>(0, gsl::narrow<double>(kernelLen) - 1, kernelLen);

    runPlotContext(
        [&]() {
            ImGui::NewFrame();
            ImGui::Begin("Module 07");
            if (ImPlot::BeginPlot("Input signal Plot")) {
                ImPlot::PlotLine("Input signal",
                                 t0.data(),
                                 std::data(get1kHzAnd15kHzSignal()),
                                 gsl::narrow<int>(std::size(get1kHzAnd15kHzSignal())));
                ImPlot::EndPlot();
            }
            if (ImPlot::BeginPlot("Output signal Plot")) {
                ImPlot::PlotLine("Output signal",
                                 t1.data(),
                                 std::data(output),
                                 gsl::narrow<int>(std::size(output)));
                ImPlot::EndPlot();
            }
            if (ImPlot::BeginPlot("Filter kernel Plot")) {
                ImPlot::PlotLine("Filter kernel",
                                 t2.data(),
                                 std::data(kernel),
                                 gsl::narrow<int>(std::size(kernel)));
                ImPlot::EndPlot();
            }
            ImGui::End();
            ImGui::Render();
        },
        1024,
        768);

    return EXIT_SUCCESS;
}