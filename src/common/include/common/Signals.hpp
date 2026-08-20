#pragma once

#include "common/Types.hpp"

/**
 * Returns input signal with contains 1 kHz and 15 kHz components
 */
InputSignal
get1kHzAnd15kHzSignal();

/**
 * Returns filter kernel (impulse response) of low-pass filter
 * with cut-off frequency equal 6 kHz
 */
InputSignal
getLowPassImpulseResponse();

/**
 * Electrocardiogram (ECG) signal
 */
InputSignal
get640EcgSignal();