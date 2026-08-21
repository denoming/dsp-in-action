#pragma once

#include "common/Types.hpp"

/**
 * Calculates the discrete Fourier transform of a signal
 * @param signal Input signal
 * @param reX Real part of the signal
 * @param imX Imaginary part of the signal
 */
void
dft(InputSignal signal, OutputSignal reX, OutputSignal imX);

/**
 * Calculates the inverse discrete Fourier transform of a signal
 * @param reX Real part of the signal
 * @param imX Imaginary part of the signal
 * @param output Output signal
 */
void
idft(InputSignal reX, InputSignal imX, OutputSignal output);

/**
 * Calculates the complex discrete Fourier transform of a signal
 * @param timeReX Real part of the signal
 * @param timeImX Imaginary part of the signal
 * @param freqReX Real part of the frequency domain signal
 * @param freqImX Imaginary part of the frequency domain signal
 */
void
cdft(InputSignal timeReX, InputSignal timeImX, OutputSignal freqReX, OutputSignal freqImX);

/**
 * Calculates the magnitude of a signal given real and imaginary parts
 * @param reX Real part of the signal
 * @param imX Imaginary part of the signal
 * @param output Magnitude of the signal
 */
void
getMag(InputSignal reX, InputSignal imX, OutputSignal output);
