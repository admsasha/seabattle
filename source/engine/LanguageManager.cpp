#include "LanguageManager.h"

#include <fstream>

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
    localeLang = lang;

    std::string asset_path = AssetManager::pathAssets();
    if (std::filesystem::exists(asset_path+"/translates/"+localeLang+".json")){
        setTranslationFile(asset_path+"/translates/"+localeLang+".json");
    }else{
        localeLang = "en";
    }
}

void LanguageManager::setTranslationFile(std::string filename){
    std::ifstream file(filename);
    translateData = nlohmann::json::parse(file);
}

std::string LanguageManager::tr(std::string_view str){
    if (translateData.contains(str)){
        return translateData[str];
    }
    return std::string(str);
}
