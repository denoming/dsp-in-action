#include "common/Plot.hpp"
#include "common/Signals.hpp"
#include "common/Utility.hpp"
#include "common/Types.hpp"

#include <gsl-lite/gsl-lite.hpp>

#include <cmath>

namespace gsl = gsl_lite;

constexpr double PI2X = 2 * M_PI;

static void
dft(const InputSignal signal, OutputSignal reX, OutputSignal imX)
{
    gsl::index i{}, j{}, k{};

    for (j = 0; j < gsl::narrow<gsl::index>(signal.size() / 2); ++j) {
        reX[j] = 0;
        imX[j] = 0;
    }

    for (k = 0; k < gsl::narrow<gsl::index>(signal.size() / 2); ++k) {
        for (i = 0; i < gsl::narrow<gsl::index>(signal.size()); ++i) {
            const auto arg = PI2X * static_cast<double>(k * i) / static_cast<double>(signal.size());
            reX[k] += signal[i] * std::cos(arg);
            imX[k] -= signal[i] * std::sin(arg);
        }
    }
}

static void
idft(OutputSignal output, const InputSignal reX, const InputSignal imX)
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

int
main()
{
    const size_t signalLength = get1kHzAnd15kHzSignal().size();
    const auto t = linspace<double>(0, gsl::narrow<double>(signalLength) - 1, signalLength);

    // Time domain => Frequency domain
    std::vector<double> reX(signalLength / 2);
    std::vector<double> imX(signalLength / 2);
    dft(get1kHzAnd15kHzSignal(), reX, imX);

    // Frequency domain => Time domain
    std::vector<double> signal(signalLength);
    idft(signal, reX, imX);

    runPlotContext(
        [&]() {
            ImGui::NewFrame();
            ImGui::Begin("Module 03");
            if (ImPlot::BeginPlot("Input Signal Plot")) {
                ImPlot::PlotLine("Input Signal",
                                 t.data(),
                                 std::data(get1kHzAnd15kHzSignal()),
                                 gsl::narrow<int>(std::size(get1kHzAnd15kHzSignal())));
                ImPlot::EndPlot();
            }
            if (ImPlot::BeginPlot("reX Plot")) {
                ImPlot::PlotLine("reX", t.data(), std::data(reX), gsl::narrow<int>(std::size(reX)));
                ImPlot::EndPlot();
            }
            if (ImPlot::BeginPlot("imX Plot")) {
                ImPlot::PlotLine("imX", t.data(), std::data(imX), gsl::narrow<int>(std::size(imX)));
                ImPlot::EndPlot();
            }
            if (ImPlot::BeginPlot("Input Signal (IDFT) Plot")) {
                ImPlot::PlotLine("Input Signal (IDFT)",
                                 t.data(),
                                 std::data(signal),
                                 gsl::narrow<int>(std::size(signal)));
                ImPlot::EndPlot();
            }
            ImGui::End();
            ImGui::Render();
        },
        1024,
        768);

    return EXIT_SUCCESS;
}