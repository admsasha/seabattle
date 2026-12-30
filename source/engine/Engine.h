#pragma once

#include <string>
#include <unordered_map>
#include <memory>
#include <functional>
#include <stdexcept>

#include <SDL3/SDL.h>

#include "LanguageManager.h"

#include "ScreenParams.h"
#include "AssetManager.h"
#include "MixerManager.h"


class Screen;

class Engine {
    private:
        SDL_Window* window = nullptr;
        SDL_Renderer* renderer = nullptr;
        bool running = true;

        AssetManager assetManager;
        MixerManager mixerManager;

        float template_width;
        float template_height;

        std::unordered_map<std::string, std::shared_ptr<Screen>> screenFactory;
        std::shared_ptr<Screen> currentScreen;
        std::string nextScreenName;
        ScreenParams nextParams;

        LanguageManager languageManager;

        void updateScreenTransition();

    public:
        Engine() = default;
        ~Engine();

        bool init(const std::string& title, int width, int height);
        void run();
        void stop() { running = false; }

        SDL_FRect getWindowSize();
        SDL_FRect getTemplateWindowSize();
        float scale();

        void setWindowIcon(const std::string &filename);

        template<typename T>
        void registerScreen(const std::string& name) {
            screenFactory[name] = std::make_shared<T>(*this);
        }

        void changeScreen(const std::string& name,const ScreenParams &params = ScreenParams{});
        
        float getTemplateWidth() const { return template_width;}
        float getTemplateHeight() const { return template_height;}

        SDL_FPoint getMousePointFromEvent(const SDL_Event &event);

        LanguageManager& getLanguageManager(){return languageManager;}

        SDL_Renderer* getRenderer() const { return renderer; }
        AssetManager& getAssets() { return assetManager; }
        MixerManager& getMixer() { return mixerManager; }
};
