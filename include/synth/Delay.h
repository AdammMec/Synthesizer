//
// Created by adamm on 01/06/2025.
//

#ifndef DELAY_H
#define DELAY_H
#include <vector>
#include "SynthParameters.h"


class Delay {
private:
    int readIndex = 0;
    int writeIndex = 0;
    float max = 2.0f;
    std::vector<float> buffer;
public:
    void process(float* outputBuffer, SynthParameters synth_parameters, unsigned long framesPerBuffer,double currentTimeInSeconds, int sampleRate);
};



#endif //DELAY_H
