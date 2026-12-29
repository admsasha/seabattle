#pragma once

#include <string>
#include <unordered_map>
#include <memory>

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

#include "EngineTypes.hpp"

class AssetManager {
private:
    SDL_Renderer* renderer = nullptr;
    
    std::unordered_map<std::string, EngineTypes::TexturePtr> textures;
    std::unordered_map<std::string, EngineTypes::FontPtr> listFonts;


public:
    static std::string pathAssets();

    AssetManager();
    ~AssetManager() = default;

    void init(SDL_Renderer* renderer);

    void cleanup();
    SDL_Texture* getTexture(const std::string& filePath);
    TTF_Font* getFont(const std::string &fontName, float ptsize);

};
