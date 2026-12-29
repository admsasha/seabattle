#include "WText.h"

#include <format>
#include <functional>
#include <filesystem>

#include "engine/Engine.h"

WText::WText(Engine& engine, float x, float y) : Widget{engine,x,y,0,0} {
}

WText::~WText() {

}

void WText::setText(const std::string &text,
                   const std::string &fontName,
                   float ptsize,
                   SDL_Color color,
                   SDL_Color bgColor,
                   TextRenderMode renderMode,
                   TTF_HorizontalAlignment aligment
) {
    this->fontName = fontName;
    this->ptsize = ptsize;
    this->color = color;
    this->renderMode = renderMode;
    this->aligment = aligment;

    setText(text);
}

void WText::setText(const std::string &text) {
    if (fontName.empty()) return;
    if (text.empty()){
        setTexture(nullptr);
        return;
    };

    SDL_Surface *surface = nullptr;

    std::hash<std::string> hasher;
    std::string color_str = std::format("{:02}{:02}{:02}", color.r, color.g, color.b);
    std::string bg_color_str = std::format("{:02}{:02}{:02}", bgColor.r, bgColor.g, bgColor.b);
    std::string key = std::format("{}_{}_{}_{}_{}_{}", text, fontName, ptsize, color_str, bg_color_str, static_cast<int>(renderMode));

#if defined(__ANDROID__)
    std::string cache_filename =std::format("{}/surface_text/{}.png",SDL_GetAndroidCachePath(),hasher(key));
#else
    std::string cache_filename =std::format("surface_text/{}.png",hasher(key));
#endif    

    if (!cached || !std::filesystem::exists(cache_filename)) {
        TTF_Font *font = getEngine().getAssets().getFont(fontName, ptsize);
        if (!font) {
            SDL_LogError(SDL_LOG_CATEGORY_CUSTOM, "[WText::setText] Failed to load font %s: %s", fontName.c_str(), SDL_GetError());
            return;
        }

        TTF_SetFontWrapAlignment(font, aligment);

        switch (renderMode) {
            case TextRenderMode::Solid:
                surface = TTF_RenderText_Solid_Wrapped(font, text.c_str(), text.size(), color,0);
                break;
            case TextRenderMode::Shaded:
                surface = TTF_RenderText_Shaded_Wrapped(font, text.c_str(), text.size(), color, bgColor,0);
                break;
            case TextRenderMode::Blended:
                surface = TTF_RenderText_Blended_Wrapped(font, text.c_str(), text.size(), color,0);
                break;
            case TextRenderMode::LCD:
                surface = TTF_RenderText_LCD_Wrapped(font, text.c_str(), text.size(), color, bgColor,0);
                break;
            default:
                break;
        }

        if (cached and surface) {
            IMG_SavePNG(surface, cache_filename.c_str());
        }
    } else {
        surface = IMG_Load(cache_filename.c_str());
    }

    if (!surface) {
        SDL_LogError(SDL_LOG_CATEGORY_CUSTOM, "[WText::setText] Text rendering failed: %s", SDL_GetError());
        return;
    }

    setWidth(surface->w);
    setHeight(surface->h);

    SDL_Texture *txr = SDL_CreateTextureFromSurface(getEngine().getRenderer(), surface);
    setTexture(std::move(txr));

    SDL_DestroySurface(surface);
}

// Перерестить объект в цент указанного блока
void WText::moveToCenter(float x, float y, float w, float h){
    SDL_FRect rect = getRect();

    setX(x+(w-rect.w)/2);
    setY(y+(h-rect.h)/2);
}

void WText::moveToStartCenter(float x, float y, float w, float h){
    SDL_FRect rect = getRect();

    setX(x);
    setY(y+(h-rect.h)/2);
}

void WText::setCached(bool value){
    cached = value;
}
