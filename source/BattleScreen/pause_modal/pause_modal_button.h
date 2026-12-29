#pragma once

#include <memory>
#include <functional>

#include "engine/Screen.h"
#include "engine/Widget.h"
#include "engine/widgets/WImage.h"
#include "engine/widgets/WText.h"

class PauseModalButton : public Widget {
    private:
        std::function<void()> func;

    public:
        PauseModalButton(Engine& engine, float x, float y, float w, float h, const std::string &text, float ptsize, SDL_Color color, const std::string &image, std::function<void()> func);

};