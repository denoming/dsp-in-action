#include "common/Plot.hpp"
#include "common/Signals.hpp"
#include "common/Utility.hpp"
#include "common/Types.hpp"
#include "common/Fourier.hpp"

#include <gsl-lite/gsl-lite.hpp>

namespace gsl = gsl_lite;

int
main()
{
    const size_t sigLen = get1kHzAnd15kHzSignal().size();
    const auto t = linspace<double>(0, gsl::narrow<double>(sigLen) - 1, sigLen);

    // Time domain => Frequency domain
    std::vector<double> reX(sigLen / 2);
    std::vector<double> imX(sigLen / 2);
    dft(get1kHzAnd15kHzSignal(), reX, imX);

    // Frequency domain => Time domain
    std::vector<double> signal(sigLen);
    idft(reX, imX, signal);

    // Calculate magnitude given reX and imX
    std::vector<double> magnitude(sigLen / 2);
    getMag(reX, imX, magnitude);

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
            if (ImPlot::BeginPlot("Magnitude Plot")) {
                ImPlot::PlotLine("Magnitude",
                                 t.data(),
                                 std::data(magnitude),
                                 gsl::narrow<int>(std::size(magnitude)));
                ImPlot::EndPlot();
            }
            ImGui::End();
            ImGui::Render();
        },
        1024,
        768);

    return EXIT_SUCCESS;
}