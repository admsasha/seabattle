#pragma once

#include <memory>
#include <functional>

#include "engine/Screen.h"
#include "engine/Widget.h"
#include "engine/widgets/WImage.h"
#include "engine/widgets/WText.h"

class ConfirmSurrenderModal : public Widget {
    private:
        std::function<void()> func_cancel;
        std::function<void()> func_confirm;

    public:
        ConfirmSurrenderModal(Engine& engine, float x, float y);
        
        void onClick(std::function<void()> func_cancel,std::function<void()> func_confirm);

};