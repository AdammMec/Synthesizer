#ifndef SIMPLE_SYNTH_AUDIOGENERATOR_H
#define SIMPLE_SYNTH_AUDIOGENERATOR_H

#include "Delay.h"
#include "Enveloppe.h"
#include "Filtre.h"
#include "Oscillateur.h"
#include "portaudio.h"
#include "SynthParameters.h"


class AudioGenerator {
public:
    AudioGenerator(SynthParametersController* controller)
        : parameters_controller(controller) {}
    void init();

private:
    static int audioCallback( const void *inputBuffer, void *outputBuffer,
                              unsigned long framesPerBuffer,
                              const PaStreamCallbackTimeInfo* timeInfo,
                              PaStreamCallbackFlags statusFlags,
                              void *userData );

    double currentTimeInSeconds {0.0};
    SynthParametersController* parameters_controller;
    Oscillateur oscillateur;
    Enveloppe enveloppe;
    Filtre filtre;
    Delay delay;
};


#endif //SIMPLE_SYNTH_AUDIOGENERATOR_H
