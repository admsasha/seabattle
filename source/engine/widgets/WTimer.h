#pragma once

#include "engine/Widget.h"

#include <functional>


class WTimer : public Widget {
    private:
        std::function<void()> func_timeout;

        bool is_run = false;
        float set_msec;
        float passed_msec;
        
    public:
        WTimer(Engine &engine);

        void onUpdate(float deltaTime) override;

        void setTimer(float msec, std::function<void()> func);

        void start();
        void stop();
};