#pragma once

#include <string>
#include <map>

#include "SDL3_mixer/SDL_mixer.h"

class MixerManager {
private:
    MIX_Mixer *gMixer;
    MIX_Track *globalTrack;

    MIX_Mixer *gMixerMusic;
    MIX_Track *gTrackMusic;

    std::map<std::string,MIX_Audio*> listAudio;

public:
    MixerManager();

    // Удаляем копирование и присваивание
    MixerManager(const MixerManager&) = delete;
    MixerManager& operator=(const MixerManager&) = delete;

    void stop();

    bool init();
    void playSound(const std::string &name);
    void playMusic(const std::string &name);
    void stopMusic();

};
