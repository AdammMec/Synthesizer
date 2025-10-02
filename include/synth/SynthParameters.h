//
// Created by adamm on 31/05/2025.
//

#ifndef SYNTHPARAMETERS_H
#define SYNTHPARAMETERS_H
#include <mutex>

struct SynthParameters { //Default value of our parameters
    bool osc1 = true;
    bool osc2 = false;
    int waveform = 0;
    float osc1_frequency = 0.0f;
    float attack = 0.5f;
    float release = 1.0f;
    float filter_cutoff = 20000.0f;
    float filter_resonance = 0.0f;
    float delay_time = 0.1f;
    float delay_mix = 0.0f;
    int numeroNote = 0;
    bool activeKey = false;
};

class SynthParametersController { //Stock a SynthParameters, we can read it and modify it
public:
    void write(const SynthParameters& newparams);
    SynthParameters read();
private:
    SynthParameters params;
    std::mutex mutex;
};


#endif //SYNTHPARAMETERS_H
