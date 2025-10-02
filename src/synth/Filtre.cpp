//
// Created by adamm on 01/06/2025.
//

#include "synth/Filtre.h"

#include <cmath>

void Filtre::process(float *outputBuffer, SynthParameters synth_parameters, unsigned long framesPerBuffer, int sampleRate) {
    // Here i just apply the calcul that we have in the "enonce" of the project
    float q = 0.5 / (1.0 - synth_parameters.filter_resonance);
    float omega = 2.0 * M_PI * synth_parameters.filter_cutoff / sampleRate;
    float alpha = std::sin(omega) / (2.0 * q);
    float cosw = std::cos(omega);

    float norm = 1.0 / (1.0 + alpha);
    float a0 = (1.0 - cosw) * 0.5 * norm;
    float a1 = (1.0 - cosw) * norm;
    float a2 = (1.0 - cosw) * 0.5 * norm;
    float b1 = -2.0 * cosw * norm;
    float b2 = (1.0 - alpha) * norm;

    for (int i = 0; i < framesPerBuffer; i++) {
        float inL = outputBuffer[2*i];
        float inR = outputBuffer[2*i + 1];

        float outL = a0 * inL + a1 * x1L + a2 * x2L - b1 * y1L - b2 * y2L;
        float outR = a0 * inR + a1 * x1R + a2 * x2R - b1 * y1R - b2 * y2R;

        outputBuffer[2*i] = outL;
        outputBuffer[2*i + 1] = outR;

        x2L = x1L;
        x1L = inL;
        y2L = y1L;
        y1L = outL;
        x2R = x1R;
        x1R = inR;
        y2R = y1R;
        y1R = outR;
    }
}
