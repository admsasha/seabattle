#pragma once

#include "engine/Widget.h"

enum class TextRenderMode {
    Solid,
    Shaded,
    Blended,
    LCD
};

class WText : public Widget {
    private:
        std::string fontName = "";
        float ptsize = 16.0f;
        SDL_Color color = {0, 0, 0, 255};
        SDL_Color bgColor = {0, 0, 0, 255};
        TextRenderMode renderMode = TextRenderMode::Blended;
        TTF_HorizontalAlignment aligment = TTF_HorizontalAlignment::TTF_HORIZONTAL_ALIGN_INVALID;
        bool cached = false;

    public:
        ~WText() override;
        WText(Engine &engine, float x, float y);


        void setText(const std::string &text,
                     const std::string &fontName,
                     float ptsize = 16.0f,
                     SDL_Color color = {0, 0, 0, 255},
                     SDL_Color bgColor = {0, 0, 0, 255},
                     TextRenderMode renderMode = TextRenderMode::Blended,
                     TTF_HorizontalAlignment aligment = TTF_HorizontalAlignment::TTF_HORIZONTAL_ALIGN_INVALID
                    );

        void setText(const std::string &text);

        void moveToCenter(float x, float y, float w, float h);
        void moveToStartCenter(float x, float y, float w, float h);

        void setCached(bool value);
};