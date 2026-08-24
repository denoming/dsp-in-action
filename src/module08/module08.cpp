#include "common/Plot.hpp"
#include "common/Utility.hpp"
#include "common/Types.hpp"
#include "common/Signals.hpp"

#include <gsl-lite/gsl-lite.hpp>

#include <cmath>

namespace gsl = gsl_lite;

constexpr double Pi2x = 2 * M_PI;
constexpr double Pi4x = 4 * M_PI;

/**
 * Apply windowed-sinc band-pass filter using Blackman window
 *
 * @param lowerCutOffState The lower cut-off state of the filter
 * @param upperCutOffState The upper cut-off state of the filter
 * @param kernel The kernel of the band-pass filter
 * @param lowerCutOffFreq The lower cut-off frequency
 * @param upperCutOffFreq The upper cut-off frequency
 * @param input The input signal
 * @param output The output signal (after bind-pass filtering)
 */
static void
bandPassWindowedSincFilter(OutputSignal lowerCutOffState,
                           OutputSignal upperCutOffState,
                           OutputSignal kernel,
                           const double lowerCutOffFreq,
                           const double upperCutOffFreq,
                           const InputSignal input,
                           OutputSignal output)
{
    const size_t N = kernel.size();
    gsl_Assert(N > 0 and N % 2 != 0);
    const auto M = static_cast<double>(N - 1);
    double kernelSum{};

    // 1. Calculate low-pass kernel with Hamming window
    for (size_t n = 0; n < N; ++n) {
        double sincValue{};
        if (const double d0 = static_cast<double>(n) - M / 2.0; std::abs(d0) < DBL_EPSILON) {
            sincValue = 2.0 * lowerCutOffFreq;
        } else {
            sincValue = std::sin(Pi2x * lowerCutOffFreq * d0) / (M_PI * d0);
        }
        const double window = 0.42 - 0.5 * std::cos(Pi2x * static_cast<double>(n) / M)
                              + 0.08 * std::cos(Pi4x * static_cast<double>(n));
        lowerCutOffState[n] = sincValue * window;
        kernelSum += lowerCutOffState[n];
    }
    // 1a. Normalize kernel for unity gain
    for (auto& k : lowerCutOffState) {
        k /= kernelSum;
    }

    // 2. Calculate the second low-pass filter kernel
    for (size_t n = 0; n < N; ++n) {
        double sincValue{};
        if (const double d0 = static_cast<double>(n) - M / 2.0; std::abs(d0) < DBL_EPSILON) {
            sincValue = 2.0 * upperCutOffFreq;
        } else {
            sincValue = std::sin(Pi2x * upperCutOffFreq * d0) / (M_PI * d0);
        }
        const double window = 0.42 - 0.5 * std::cos(Pi2x * static_cast<double>(n) / M)
                              + 0.08 * std::cos(Pi4x * static_cast<double>(n));
        upperCutOffState[n] = sincValue * window;
        kernelSum += upperCutOffState[n];
    }
    // 2a. Normalize kernel for unity gain
    for (auto& k : upperCutOffState) {
        k /= kernelSum;
    }

    // 2. Change low-pass filter to high-pass filter using spectral inversion
    for (size_t i = 0; i < N; ++i) {
        upperCutOffState[i] = -upperCutOffState[i];
    }
    upperCutOffState[N / 2] += 1.0;

    // 3. Add low-pass filter kernel to high-pass filter kernel to form a band-reject filter kernel
    for (size_t i = 0; i < N; ++i) {
        kernel[i] = lowerCutOffState[i] + upperCutOffState[i];
    }

    // 4. Change band-reject filter to band-pass filter using spectral inversion
    for (size_t i = 0; i < N; ++i) {
        kernel[i] = -kernel[i];
    }
    kernel[N / 2] += 1.0;

    // 5. Convolve the input signal and the filter kernel
    for (size_t j = N; j < output.size(); ++j) {
        output[0] = 0;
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
    std::vector<double> lowerCutOffState(kernelLen);
    std::vector<double> upperCutOffState(kernelLen);

    // Pass only 1kHz component using band-pass filter
    bandPassWindowedSincFilter(lowerCutOffState,
                               upperCutOffState,
                               kernel,
                               0.002 /* From 0.10 kHz */,
                               0.110 /* Up to 5.28 kHz */,
                               get1kHzAnd15kHzSignal(),
                               output);

    const auto t0 = linspace<double>(0, gsl::narrow<double>(inputLen) - 1, inputLen);
    const auto t1 = linspace<double>(0, gsl::narrow<double>(outputLen) - 1, outputLen);
    const auto t2 = linspace<double>(0, gsl::narrow<double>(kernelLen) - 1, kernelLen);

    runPlotContext(
        [&]() {
            ImGui::NewFrame();
            ImGui::Begin("Module 08");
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