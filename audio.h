#ifndef AUDIO_H
#define AUDIO_H

#include <string>
#pragma once

void playMusic(const std::string& trackName);   // loops assets/audio/<trackName>.mp3
void stopMusic();

#endif
