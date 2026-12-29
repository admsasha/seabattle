#pragma once

#include "engine/Screen.h"
#include "sound_effect.h"

class MainScreen : public Screen {
    private:
        std::shared_ptr<SoundEffect> soundEffect;

    public:
        MainScreen(Engine& engine);

        void init();

};