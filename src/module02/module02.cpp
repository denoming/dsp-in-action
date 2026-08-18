#include "common/Plot.hpp"
#include "common/Signals.hpp"
#include "common/Utility.hpp"

#include <implot.h>
#include <gsl-lite/gsl-lite.hpp>

#include <span>
#include <algorithm>

namespace gsl = gsl_lite;

static void
convolve(const std::span<const double> signal,
         const std::span<double> result,
         const std::span<const double> response)
{
    const size_t outputSize = signal.size() + response.size() - 1;
    gsl_Expects(result.size() >= outputSize);
    std::fill_n(result.begin(), outputSize, 0.0);

    for (gsl_lite::index i = 0; i < signal.size(); ++i) {
        for (gsl_lite::index j = 0; j < response.size(); ++j) {
            result[i + j] += signal[i] * response[j];
        }
    }
}

int
main()
{
    const std::vector t = linspace<double>(0, 10, 1000);

    const auto& signal = get1kHzAnd15kHzSignal();
    const auto& response = getLowPassImpulseResponse();

    std::vector<double> result;
    const size_t outputSize = signal.size() + response.size() - 1;
    result.resize(outputSize);

    convolve(signal, result, response);

    runPlotContext([&]() {
        ImGui::NewFrame();
        ImGui::Begin("Module 02");
        if (ImPlot::BeginPlot("Signal Plot")) {
            ImPlot::PlotLine("Signal",
                             t.data(),
                             std::data(signal),
                             gsl::narrow<int>(std::size(signal)));
            ImPlot::EndPlot();
        }
        if (ImPlot::BeginPlot("Impulse Response Plot")) {
            ImPlot::PlotLine("Impulse Response",
                             t.data(),
                             std::data(response),
                             gsl::narrow<int>(std::size(response)));
            ImPlot::EndPlot();
        }
        if (ImPlot::BeginPlot("Result Plot")) {
            ImPlot::PlotLine("Result",
                             t.data(),
                             std::data(result),
                             gsl::narrow<int>(std::size(result)));
            ImPlot::EndPlot();
        }
        ImGui::End();
        ImGui::Render();
    }, 1024, 768);

    return EXIT_SUCCESS;
}