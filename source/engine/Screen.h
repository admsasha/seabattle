#pragma once

#include "Engine.h"
#include "Widget.h"

#include <format>
#include <string>
#include <string_view>

class Engine;

class Screen {
    protected:
        Engine& engine;
        std::shared_ptr<Widget> rootWidget;
    
    public:
        explicit Screen(Engine& engine);
        virtual ~Screen() = default;


        virtual void onEnter(const ScreenParams &params) {}
        virtual void onExit() {}
        virtual void onUpdate(float deltaTime){}
        virtual void onWindowResized(const SDL_Event &event){}
        virtual void onMouseMotion(const SDL_Event &event){}
        virtual void onMouseButtonDown(const SDL_Event& event){}
        virtual void onMouseButtonUp(const SDL_Event& event){}

        
        template<typename T, typename... Args>
        std::shared_ptr<T> createChild(Args&&... args) {
            return rootWidget->createChild<T>(std::forward<Args>(args)...);
        }

        template <class... Args>
        std::string tr(std::string_view key, Args&&... args) const {
            const std::string fmt = engine.getLanguageManager().tr(key);
            return std::vformat(fmt, std::make_format_args(args...));
        }        

        void removeChild(const std::shared_ptr<Widget>& child);

        void setBackground(const std::string &filename);

        void handleEvent(const SDL_Event& event);
        void update(float deltaTime);
        void render();
};
