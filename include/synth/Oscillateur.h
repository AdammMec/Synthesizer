//
// Created by adamm on 01/06/2025.
//

#ifndef OSCILLATEUR_H
#define OSCILLATEUR_H
#include "SynthParameters.h"


class Oscillateur {
private:
    float phaseOsc1 = 0.0f;
    float phaseOsc2 = 0.0f;
public:
    void process(float* outputBuffer, SynthParameters synth_parameters, unsigned long framesPerBuffer, int sampleRate);
    void oscGenerator(float* outputBuffer, SynthParameters synth_parameters, unsigned long framesPerBuffer, int sampleRate, float phaseStep, float& phase);
};



#endif //OSCILLATEUR_H
