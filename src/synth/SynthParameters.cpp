//
// Created by adamm on 01/06/2025.
//

#include "synth/SynthParameters.h"

void SynthParametersController::write(const SynthParameters& newparams) {
    std::lock_guard<std::mutex> lock(mutex); //Lock the ressources for the others threads
    params = newparams;
}

SynthParameters SynthParametersController::read() {
    std::lock_guard<std::mutex> lock(mutex);
    return params;
}
