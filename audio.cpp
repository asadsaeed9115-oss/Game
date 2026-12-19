#include "audio.h"
#include <windows.h>
#include <mmsystem.h>

void playMusic(const std::string& trackName) {
    // close whatever is playing (harmless if nothing is)
    mciSendStringA("close music", NULL, 0, NULL);
    std::string openCmd = "open \"assets/audio/" + trackName +
                          ".mp3\" type mpegvideo alias music";
    mciSendStringA(openCmd.c_str(), NULL, 0, NULL);
    mciSendStringA("play music repeat", NULL, 0, NULL);
}

void stopMusic() {
    mciSendStringA("stop music", NULL, 0, NULL);
    mciSendStringA("close music", NULL, 0, NULL);
}
