//
// Created by adamm on 01/06/2025.
//

#ifndef FILTRE_H
#define FILTRE_H

#include "SynthParameters.h"



class Filtre {
public:
    void process(float* outputBuffer, SynthParameters synth_parameters, unsigned long framesPerBuffer, int sampleRate);
private:
    float x1L = 0.0f;
    float x2L = 0.0f;
    float y1L = 0.0f;
    float y2L = 0.0f;
    float x1R = 0.0f;
    float x2R = 0.0f;
    float y1R = 0.0f;
    float y2R = 0.0f;
};



#endif //FILTRE_H
