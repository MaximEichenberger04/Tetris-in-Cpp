#include "platform/terminal/MusicPlayer.h"
#include <chrono>
#include <thread>
#include <iostream>
int main() {
    MusicPlayer music;
    music.playLoop();
    music.playLoop();
    std::this_thread::sleep_for(std::chrono::milliseconds(300));
    music.stop();
    music.stop();
    music.playLoop();
    std::cout << "Embedded WAV playback accepted; repeated start/stop completed.\n";
}
