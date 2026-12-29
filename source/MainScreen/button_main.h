#pragma once

#include <string>
#include <string_view>

#include "engine/Screen.h"
#include "engine/Widget.h"

class ButtonMain : public Widget {
    private:
        std::function<void(const SDL_Event& event)> func;

    public:
        ButtonMain(Engine& engine, float x, float y, const std::string &status,std::string text);

        void onClick(std::function<void(const SDL_Event& event)> func);
};