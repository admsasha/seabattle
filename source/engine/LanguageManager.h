#pragma once

#include <string>
#include <string_view>
#include <map>

#include "nlohmann/json.hpp"

class LanguageManager {
    private:
        std::string localeLang = "en";      
        nlohmann::json translateData;

        // установить файл переводов
        bool setTranslationFile(std::string filename);

    public:
        LanguageManager();

        std::string getLanguage();
        void setLanguage(std::string lang);

        std::string tr(std::string_view str);
};
    
