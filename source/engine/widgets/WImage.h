#pragma once

#include "engine/Widget.h"

class WImage : public Widget {
    private:
        
    public:
        WImage(Engine &engine, float x, float y, float w, float h, const std::string &textureName="");
};