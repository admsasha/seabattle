#pragma once

#include "engine/Screen.h"
#include "engine/Widget.h"

class ButtonIcon : public Widget {
    private:
        std::function<void(const SDL_Event& event)> func;

    public:
        ButtonIcon(Engine& engine, float x, float y, const std::string &icon_name);

        void onClick(std::function<void(const SDL_Event& event)> func);
};