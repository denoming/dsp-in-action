#pragma once

#include <imgui.h>
#include <implot.h>

#include <functional>

using PlotCallback = std::function<void()>;

void
runPlotContext(const PlotCallback& callback, int width = 800, int height = 600);