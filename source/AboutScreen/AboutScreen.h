#pragma once

#include "engine/Screen.h"
#include "sound_effect.h"


class AboutScreen : public Screen {
    private:
        std::shared_ptr<SoundEffect> soundEffect;
        
        bool isFirstLoad = true;

    public:
        AboutScreen(Engine& engine);
        void init();

        void onEnter(const ScreenParams &params) override;
};