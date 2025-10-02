
#ifndef TESTINSTRUCT_MAINWINDOW_H
#define TESTINSTRUCT_MAINWINDOW_H

#include <SDL3/SDL.h>
#include "synth/SynthParameters.h"

class MainWindow {
public :
    MainWindow(SynthParametersController* controller):
    parameters_controller(controller) {}
    void init();
    void run();
private:
    SynthParameters guiParams;
    SynthParametersController* parameters_controller;
    void draw();
    SDL_Window* window { nullptr };
    SDL_Renderer* renderer { nullptr };
};

#endif //TESTINSTRUCT_MAINWINDOW_H
