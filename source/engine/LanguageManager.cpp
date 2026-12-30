#include "LanguageManager.h"

#include <fstream>
#include <algorithm>

#include "SDL3/SDL_locale.h"

#include "engine/AssetManager.h"

LanguageManager::LanguageManager(){
    localeLang = "en";
    translateData = nlohmann::json::parse("{}");

    int *count=NULL;
    SDL_Locale **locales = SDL_GetPreferredLocales(count);
    if (locales){
        if (locales[0]->language){
            localeLang = std::string(locales[0]->language);
        }
    }
    SDL_free(locales);

    setLanguage(localeLang);
}

std::string LanguageManager::getLanguage(){
    return localeLang;
}

void LanguageManager::setLanguage(std::string lang){
    std::transform(lang.begin(), lang.end(), lang.begin(), ::tolower);

    localeLang = lang;

    std::string asset_path = AssetManager::pathAssets();
    if (!setTranslationFile(asset_path+"translates/"+localeLang+".json")){
        localeLang = "en";
    }
}

bool LanguageManager::setTranslationFile(std::string filename){
    size_t size;
    char* data = (char*)SDL_LoadFile(filename.c_str(), &size);
    if (!data) {
        printf("error load file: %s\n", SDL_GetError());
        return false;
    }

    try {
        translateData = nlohmann::json::parse(data);
    } catch (...) {
        SDL_Log("[setTranslationFile] Error parsing json");
        return false;
    }

    return true;
}

std::string LanguageManager::tr(std::string_view str){
    if (translateData.contains(str)){
        return translateData[str];
    }
    return std::string(str);
}
