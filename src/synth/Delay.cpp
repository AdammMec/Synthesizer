//
// Created by adamm on 01/06/2025.
//

#include "synth/Delay.h"

void Delay::process(float *outputBuffer, SynthParameters synth_parameters, unsigned long framesPerBuffer, double currentTimeInSeconds, int sampleRate) {
    int delay = static_cast<int>(synth_parameters.delay_time*sampleRate);
    int maxSamples = static_cast<int>(max * sampleRate); // Max value is the highest time of delay we can use, it's 2 in our configuration, so 44100*2 = 88200

    if (buffer.size() != maxSamples * 2) {
        buffer.resize(maxSamples * 2, 0.0f); //initialize the circular buffer with 2 * maxSamples, 88200 values multiply per 2 for the left and right sound, so 176400 values
        writeIndex = 0;
    }

    for (int i = 0; i < framesPerBuffer; i++) {
        int readIndex = writeIndex - delay;
        if (readIndex < 0) {
            readIndex += buffer.size(); // If the delay is bigger than the write index, we add the buffer size to read at the end of the buffer.
        }

        outputBuffer[2 * i] += synth_parameters.delay_mix * buffer[readIndex]; // Here we potentially pass the limits of 0,5 -0,5 high, but it's the formula that we have in the "enonce"
        outputBuffer[2 * i + 1] += synth_parameters.delay_mix * buffer[(readIndex + 1) % buffer.size()];

        buffer[writeIndex] = outputBuffer[2 * i]; //We write at the writeindex in the buffer the actual value of the outpubuffer to potentially modify the next samples with it
        buffer[(writeIndex + 1) % buffer.size()] = outputBuffer[2 * i + 1];

        writeIndex = (writeIndex + 2) % buffer.size(); //If we reached the end of the buffer, we come back to 0, else we juste add 2
    }
}
