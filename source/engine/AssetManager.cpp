#include "AssetManager.h"

#include <filesystem>
#include <format>

std::string AssetManager::pathAssets(){
    const char* platformName = SDL_GetPlatform();

    if (strcmp(platformName, "Android") == 0) {
        return "";
    }
    if (strcmp(platformName, "Windows") == 0) {
       return "assets/";
    }
    if (strcmp(platformName, "Linux") == 0) {
        if (std::filesystem::is_directory(std::filesystem::path("assets"))) {
            return "assets/";
        }
        if (std::filesystem::is_directory(std::filesystem::path("/usr/share/seabattle/assets/"))) {
            return "/usr/share/seabattle/assets/";
        }

        return "/usr/share/seabattle/assets/";
    }

    return "";

}

AssetManager::AssetManager() {}

void AssetManager::init(SDL_Renderer *renderer){
    this->renderer = renderer;
}

void AssetManager::cleanup(){
    textures.clear();
    listFonts.clear();
}

SDL_Texture *AssetManager::getTexture(const std::string &filePath){
    if (!renderer) return nullptr;
    if (filePath.empty()) return nullptr;
   
    auto it = textures.find(filePath);
    if (it != textures.end()) {
        return it->second.get();
    }

    std::string filename = pathAssets()+filePath;

    SDL_Surface* surface = IMG_Load(filename.c_str());
    if (!surface) {
        SDL_LogError(SDL_LOG_CATEGORY_CUSTOM, "[AssetManager::getTexture] error IMG_Load %s",filename.c_str());
        SDL_Log("Failed to load image %s: %s", filePath.c_str(), SDL_GetError());
        return nullptr;
    }

    SDL_Texture* rawTexture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_DestroySurface(surface);

    if (!rawTexture) {
        SDL_Log("Failed to create texture from %s: %s", filePath.c_str(), SDL_GetError());
        return nullptr;
    }

    textures[filePath] = EngineTypes::TexturePtr(rawTexture);
    return rawTexture;
}

TTF_Font *AssetManager::getFont(const std::string &fontName, float ptsize){
    if (fontName.empty()) return nullptr;

    TTF_Font *font;
    std::string key = std::format("{}-{}",fontName,ptsize);
    std::string filename = pathAssets()+fontName;

    auto it = listFonts.find(key);
    if (it != listFonts.end()) {
        return it->second.get();
    }

    // Если в кэше еще нет этого шрифта, создаем
    SDL_Log("[AssetManager::getFont] create font: %s",key.c_str());
    font = TTF_OpenFont((filename).c_str(), ptsize);
    if (!font) {
        SDL_LogError(SDL_LOG_CATEGORY_CUSTOM, "[AssetManager::getFont] Failed to load font %s: %s", (filename).c_str(), SDL_GetError());
        return nullptr;
    }

    listFonts[key] = EngineTypes::FontPtr(font);
    return font;
}
