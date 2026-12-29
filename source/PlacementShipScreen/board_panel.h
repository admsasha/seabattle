#pragma once

#include <memory>

#include "engine/Screen.h"
#include "engine/Widget.h"
#include "engine/widgets/WImage.h"
#include "engine/widgets/WText.h"

class BoardPanel : public Widget {
    private:
        std::shared_ptr<WImage> board;

    public:
        BoardPanel(Engine& engine, float x, float y);

        SDL_Point getPoint(float mouseX, float mouseY);
        SDL_FPoint getPositionPoint(int x, int y);

};