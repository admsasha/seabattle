#pragma once

#include <memory>
#include <functional>

#include "engine/Widget.h"
#include "engine/widgets/WImage.h"


class ButtonBack : public Widget {
    private:
        std::function<void()> func;

    public:
        ButtonBack(Engine& engine, float x, float y, std::function<void()> func);

};