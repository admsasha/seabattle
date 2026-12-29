#pragma once

#include "engine/Engine.h"
#include "engine/Widget.h"

class ConfirmLeave : public Widget {
    private:
        std::function<void()> func_cancel;
        std::function<void()> func_confirm;

    public:
        ConfirmLeave(Engine& engine);

        void onClick(std::function<void()> func_cancel,std::function<void()> func_confirm);

};