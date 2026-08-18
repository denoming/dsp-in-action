#include "common/Plot.hpp"
#include "common/Signals.hpp"
#include "common/Utility.hpp"
#include "common/Types.hpp"

#include <implot.h>
#include <gsl-lite/gsl-lite.hpp>

namespace gsl = gsl_lite;

static void
calcRunningSum(const InputSignal input, OutputSignal output)
{
    output[0] = input[0];
    for (gsl::index i{1}; i < input.size(); ++i) {
        output[i] = output[i - 1] + input[i];
    }
}

static void
calcFirstDiff(const InputSignal input, OutputSignal output)
{
    output[0] = -input[0];
    for (gsl::index i{1}; i < input.size(); ++i) {
        output[i] = input[i] - input[i - 1];
    }
}

int
main()
{
    const std::vector t = linspace<double>(0, 10, 1000);

    const InputSignal inputSignal = get1kHzAnd15kHzSignal();
    std::vector<double> outputSignal0(inputSignal.size());
    calcRunningSum(inputSignal, outputSignal0);
    std::vector<double> outputSignal1(inputSignal.size());
    calcFirstDiff(inputSignal, outputSignal1);

    runPlotContext([&]() {
        ImGui::NewFrame();
        ImGui::Begin("Module 03");
        if (ImPlot::BeginPlot("InputSignal Plot")) {
            ImPlot::PlotLine("InputSignal",
                             t.data(),
                             std::data(get1kHzAnd15kHzSignal()),
                             gsl::narrow<int>(std::size(get1kHzAnd15kHzSignal())));
            ImPlot::EndPlot();
        }
        if (ImPlot::BeginPlot("RunningSum Plot")) {
            ImPlot::PlotLine("RunningSum",
                             t.data(),
                             std::data(outputSignal0),
                             gsl::narrow<int>(std::size(outputSignal0)));
            ImPlot::EndPlot();
        }
        if (ImPlot::BeginPlot("FirstDiff Plot")) {
            ImPlot::PlotLine("FirstDiff",
                             t.data(),
                             std::data(outputSignal1),
                             gsl::narrow<int>(std::size(outputSignal1)));
            ImPlot::EndPlot();
        }
        ImGui::End();
        ImGui::Render();
    }, 1024, 768);

    return EXIT_SUCCESS;
}