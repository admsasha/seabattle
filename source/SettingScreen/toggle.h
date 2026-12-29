#pragma once

#include <functional>

#include "engine/Widget.h"

class Toggle : public Widget {
    private:
        bool status = true;
        std::function<void()> func;

    public:
        Toggle(Engine& engine, float x, float y);

        void setToggle(bool status);
        bool getStatus();

        void onClick(std::function<void()> func);

};