#pragma once

#include "engine/Engine.h"
#include "engine/Widget.h"

class PauseModal : public Widget {
    private:
        std::function<void()> func_continue;
        std::function<void()> func_restart;
        std::function<void()> func_settings;
        std::function<void()> func_exit;

        

    public:
        PauseModal(Engine& engine);

        void onClick(std::function<void()> func_continue,std::function<void()> func_restart,std::function<void()> func_settings,std::function<void()> func_exit);

};