#include <iostream>
#include "synth/AudioGenerator.h"

constexpr int FRAMES_PER_BUFFER {256};
constexpr int SAMPLE_RATE {44100};

void AudioGenerator::init() {
    oscillateur = Oscillateur();
    enveloppe = Enveloppe();
    filtre = Filtre();
    delay = Delay();
    PaError errorInit = Pa_Initialize();
    if( errorInit != paNoError ) {
        std::cerr << "PortAudio error in Pa_Initialize(): "
                  << Pa_GetErrorText( errorInit ) << std::endl;
        return;
    }

    PaError errorStream;
    PaStream *stream;

    errorStream = Pa_OpenDefaultStream(&stream,
                                       0,
                                       2,
                                       paFloat32,
                                       SAMPLE_RATE,
                                       FRAMES_PER_BUFFER,
                                       audioCallback,
                                       this );

    errorStream = Pa_StartStream( stream );
    if( errorStream != paNoError ) {
        std::cerr << "PortAudio error in Pa_StartStream(): "
                  << Pa_GetErrorText( errorStream ) << std::endl;
    }
}

int AudioGenerator::audioCallback(const void *inputBuffer,
                                  void *outputBuffer,
                                  unsigned long framesPerBuffer,
                                  const PaStreamCallbackTimeInfo *timeInfo,
                                  PaStreamCallbackFlags statusFlags,
                                  void *userData) {
    auto* generator = static_cast<AudioGenerator*>(userData); // On récupère "this" via userData, en gros on récupère notre propre objet
    generator->currentTimeInSeconds += static_cast<double>(framesPerBuffer)/ SAMPLE_RATE;

    SynthParameters synthParams = generator->parameters_controller->read(); // Read the parameters
    float* out = static_cast<float*>(outputBuffer); // On transforme l'adresse en float pour que la sortie puisse se faire

    // We're modifing our buffer with several proccess that modify the sound
    generator->oscillateur.process(out, synthParams, framesPerBuffer, SAMPLE_RATE);
    generator->enveloppe.process(out, synthParams, framesPerBuffer, generator->currentTimeInSeconds, SAMPLE_RATE);
    generator->filtre.process(out, synthParams, framesPerBuffer, SAMPLE_RATE);
    generator->delay.process(out, synthParams, framesPerBuffer, generator->currentTimeInSeconds, SAMPLE_RATE);

    // DO STUFF WITH OUTPUTBUFFER
    // ...
    return 0;
}

