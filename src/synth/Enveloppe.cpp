//
// Created by adamm on 01/06/2025.
//

#include "synth/Enveloppe.h"

#include <iostream>
#include <ostream>

void Enveloppe::process(float *outputBuffer, SynthParameters synth_parameters, unsigned long framesPerBuffer, double currentTimeInSeconds, int sampleRate) {
    if (!synth_parameters.activeKey) {
        lastTimeOff = currentTimeInSeconds;
        for (int i = 0; i < framesPerBuffer; i++) {
            if (state != 0.0f) {
                float sec = currentTimeInSeconds  - lastTimeOn + (static_cast<double>(i)/sampleRate);
                state = 1 - sec / synth_parameters.release; // Quand le son vient de s'éteindre, sec sera à 0 car lastimeon et currenttime sont égaux, donc l'état partira de 1 et finira à 0
                if (state < 0.0f) { // Si le calcul de sec a été dans le négatif, on arrivera à moins que 0 et c'est pas bon pour notre state
                    state = 0.0f;
                }
            }
            outputBuffer[2*i] *= state; // Que state a été modifié ou non dans la boucle, on change sa valeur pour être sur qu'il émet le bon son (souvent 0 ici)
            outputBuffer[2*i + 1] *= state;
        }
    }
    if (synth_parameters.activeKey) {
        lastTimeOn = currentTimeInSeconds;
        for (int i = 0; i < framesPerBuffer; i++) {
            if (state != 1.0f) {
                float sec = currentTimeInSeconds - lastTimeOff + (static_cast<double>(i)/sampleRate); // Chaque frame ajoute un peu de temps, on prend le current + frame auquelle on retire la dernière fois que le bouton a été éteint, ce qui nous donne le temps d'activation de la touche
                state = sec / synth_parameters.attack; // Temps d'activation de la touche divisé par le temps que ça doit prendre pour être au max, et on a un ratio de 0 à 1 à appliquer sur chaque sample
                if (state > 1.0f) { //Si jamais on arrive au dessus de 1
                    state = 1.0f;
                }
            }
            outputBuffer[2*i] *= state;
            outputBuffer[2*i + 1] *= state;
        }
    }
}
