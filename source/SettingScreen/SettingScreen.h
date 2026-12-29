#pragma once

#include <memory>

#include "engine/Screen.h"
#include "toggle.h"
#include "sound_effect.h"

#include "IniConfig.h"

class SettingScreen : public Screen {
    private:
        std::shared_ptr<IniConfig> config;
        std::shared_ptr<Toggle> sound_toggle;
        //std::shared_ptr<Toggle> music_toggle;
        std::shared_ptr<SoundEffect> soundEffect;

        std::string return_url;

        void goBack();

    public:
        SettingScreen(Engine& engine);
        void init();

        void onEnter(const ScreenParams &params) override;
};