#pragma once

#include <memory>

#include "engine/Screen.h"
#include "engine/Widget.h"
#include "engine/widgets/WImage.h"
#include "engine/widgets/WText.h"

class PlacementButton : public Widget {
    private:
        std::function<void(const SDL_Event& event)> func;

    public:
        PlacementButton(Engine &engine, float x, float y, const std::string &icon, const std::string &text);

        void onClick(std::function<void(const SDL_Event& event)> func);
};