#pragma once

#include <memory>

#include "engine/Screen.h"
#include "engine/Widget.h"
#include "engine/widgets/WImage.h"
#include "engine/widgets/WText.h"

class FleetInfo : public Widget {
    private:
        std::shared_ptr<WImage> fleet_ship;
        std::shared_ptr<WText> fleet_ship_label;
        std::shared_ptr<WImage> fleet_chip;
        std::shared_ptr<WText> fleet_chip_label;
        
        int count=0;

        std::function<void(const SDL_Event& event)> func;

    public:
        FleetInfo(Engine &engine, float x, float y, int row);

        void setCount(int value);

        void onClick(std::function<void(const SDL_Event& event)> func);
};