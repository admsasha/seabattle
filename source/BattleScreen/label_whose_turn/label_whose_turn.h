#pragma once

#include <memory>
#include <string_view>

#include "engine/Screen.h"
#include "engine/Widget.h"
#include "engine/widgets/WImage.h"
#include "engine/widgets/WText.h"

class LabelWhoseTurn : public Widget {
    private:
        std::shared_ptr<WText> label;

    public:
        LabelWhoseTurn(Engine& engine, float x, float y);

        void setWhoseTurn(std::string_view whose);
        
};