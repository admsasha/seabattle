#pragma once

#include <memory>

#include "engine/Screen.h"
#include "engine/Widget.h"
#include "engine/widgets/WImage.h"
#include "engine/widgets/WText.h"
#include "ship.h"

class PlacementShip : public Widget {
    private:
        int ndecks;
        char direction;

        bool falsePlacement = false;

        void refreshImage();

    public:
        PlacementShip(Engine &engine, float x, float y, char direction, int ndecks);

        void setDirection(char direction);
        char getDirection();

        void setFalsePlacement(bool value);

        Ship toShip();
};