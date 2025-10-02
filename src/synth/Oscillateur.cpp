//
// Created by adamm on 01/06/2025.
//

#include "synth/Oscillateur.h"

#include <iostream>
#include <ostream>

#include "math.h"

const double TWO_PI = 2.0 * M_PI;

void Oscillateur::process(float* outputBuffer, SynthParameters synth_parameters, unsigned long framesPerBuffer, int sampleRate) {
    for (unsigned int i = 0; i < framesPerBuffer; i++) {
        outputBuffer[2*i] = 0;
        outputBuffer[2*i + 1] = 0;
    }
    if (synth_parameters.osc1) { //Configure OSC1 with the osc1_frequency that correspond to the offset
        float phaseStep = TWO_PI * (220* std::pow(2, synth_parameters.numeroNote/12.0f) + synth_parameters.osc1_frequency)/ sampleRate;
        oscGenerator(outputBuffer, synth_parameters, framesPerBuffer, sampleRate, phaseStep, phaseOsc1);
    }
    if (synth_parameters.osc2) { //Configure OSC2
        float phaseStep = TWO_PI * (220* std::pow(2, synth_parameters.numeroNote/12.0f))/ sampleRate;
        oscGenerator(outputBuffer, synth_parameters, framesPerBuffer, sampleRate, phaseStep, phaseOsc2);
    }

    if (synth_parameters.osc2 && synth_parameters.osc1) { //If osc1 and osc2 are on, we have to divise per 2 because we just add the two values, so we are not betwen 0,5 and -0,5 but between 1 and -1
        for (unsigned int i = 0; i < framesPerBuffer; i++) {
            outputBuffer[2*i] /= 2;
            outputBuffer[2*i + 1] /= 2;
        }
    }
}

void Oscillateur::oscGenerator(float* outputBuffer, SynthParameters synth_parameters, unsigned long framesPerBuffer, int sampleRate, float phaseStep, float& phase) {
    for (unsigned int i = 0; i < framesPerBuffer; i++) {
        if (synth_parameters.waveform == 0) {
            outputBuffer[2*i] += std::cos(phase)/2;
            outputBuffer[2*i + 1] += std::cos(phase)/2;
        }
        else if (synth_parameters.waveform == 1) {
            outputBuffer[2*i] += (phase < M_PI) ? 0.5 : -0.5;
            outputBuffer[2*i + 1] += (phase < M_PI) ? 0.5 : -0.5;
        }
        else if (synth_parameters.waveform == 2) {
            outputBuffer[2*i] += (2.0 * (phase / TWO_PI) - 1.0)* 0.5;
            outputBuffer[2*i + 1] += (2.0 * (phase / TWO_PI) - 1.0)* 0.5;
        }
        phase = std::fmod(phase + phaseStep, TWO_PI);
    }
}
