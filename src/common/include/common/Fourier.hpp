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
 * Calculates the magnitude of a signal given real and imaginary parts
 * @param reX Real part of the signal
 * @param imX Imaginary part of the signal
 * @param output Magnitude of the signal
 */
void
getMag(InputSignal reX, InputSignal imX, OutputSignal output);
