//
// Created by adamm on 01/06/2025.
//

#ifndef ENVELOPPE_H
#define ENVELOPPE_H
#include "SynthParameters.h"


class Enveloppe {
private:
    float state = 0.0f;
    float lastTimeOff = 0.0f;
    float lastTimeOn = 0.0f;
public:
    void process(float* outputBuffer, SynthParameters synth_parameters, unsigned long framesPerBuffer,double currentTimeInSeconds, int sampleRate);
};



#endif //ENVELOPPE_H
