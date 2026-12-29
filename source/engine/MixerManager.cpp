#include "MixerManager.h"

#include "AssetManager.h"

MixerManager::MixerManager() {

}

bool MixerManager::init() {
    gMixer = MIX_CreateMixerDevice( SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr );
    globalTrack = MIX_CreateTrack( gMixer );

    gMixerMusic = MIX_CreateMixerDevice( SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr );
    gTrackMusic = MIX_CreateTrack( gMixerMusic );

    return true;
}

void MixerManager::playSound(const std::string &name) {
    std::string asset_path = AssetManager::pathAssets();

    if (!listAudio.contains(name)) {
        auto musicAudio = MIX_LoadAudio(gMixer, (asset_path+name).c_str(), true);
        if (!musicAudio) {
            SDL_LogError(SDL_LOG_CATEGORY_CUSTOM, "[MixerManager::playSound] Error %s",SDL_GetError());
            return;
        }
        listAudio[name] = musicAudio;
    }

    MIX_SetTrackAudio( globalTrack, listAudio[name] );
    MIX_PlayTrack( globalTrack, 0 );

}

void MixerManager::playMusic(const std::string &name){
    std::string asset_path = AssetManager::pathAssets();

    if (!listAudio.contains(name)) {
        auto musicAudio = MIX_LoadAudio(gMixer, (asset_path+name).c_str(), true);
        if (!musicAudio) {
            SDL_LogError(SDL_LOG_CATEGORY_CUSTOM, "[MixerManager::playMusic] Error %s",SDL_GetError());
            return;
        }
        listAudio[name] = musicAudio;
    }

    MIX_SetTrackAudio( gTrackMusic, listAudio[name] );
    MIX_PlayTrack( gTrackMusic, -1 );
}

void MixerManager::stopMusic(){
    MIX_StopAllTracks(gMixerMusic,0);
}

void MixerManager::stop() {
    MIX_StopAllTracks(gMixer,0);
    MIX_StopAllTracks(gMixerMusic,0);
    for (auto pair_audio : listAudio) {
        MIX_DestroyAudio( pair_audio.second );
        pair_audio.second = nullptr;
    }
    listAudio.clear();

    MIX_DestroyTrack(globalTrack);
    MIX_DestroyTrack(gTrackMusic);
    globalTrack = nullptr;
    gTrackMusic = nullptr;

    //Free the mixer
    MIX_DestroyMixer( gMixer );
    MIX_DestroyMixer( gMixerMusic );
    gMixer = nullptr;
    gMixerMusic = nullptr;
}
