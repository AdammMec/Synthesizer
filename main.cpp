#include <iostream>
#include "ui/MainWindow.h"
#include "synth/AudioGenerator.h"
#include <thread>

int main() {
    SynthParametersController controller;

    AudioGenerator audioGenerator(&controller);
    MainWindow mainWindow(&controller);

    std::thread audioThread([&audioGenerator]() {
        audioGenerator.init();
    });

    std::thread guiThread([&mainWindow]() {
        mainWindow.init();
        mainWindow.run();
    });

    //Create two thread for the ui and the audio, we join it to the main
    audioThread.join();
    guiThread.join();
    return 0;
}
