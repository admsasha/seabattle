#pragma once

#include <vector>
#include <memory>
#include <functional>
#include <map>
#include <string>
#include <sys/types.h>
#include <format>
#include <string_view>

class Engine;

#include <SDL3/SDL_events.h>
#include <SDL3/SDL.h>

#include "Engine.h"
#include "EngineTypes.hpp"

class Widget : public std::enable_shared_from_this<Widget> {
    private:
        float x = 0, y = 0;
        uint z=0; // позиция глубины
        float width = 0, height = 0;
        bool visible = true;
        bool actionHandler = true;      // обрабатывать ли события

        std::string name = "";
        std::map<std::string,std::string> userData;
        
        Engine& engine;
        //std::weak_ptr<Widget> parent;
        Widget *parent = nullptr;
        std::vector<std::shared_ptr<Widget>> children;
        SDL_Texture *texture = nullptr;

        std::map<EngineTypes::EVENT_TYPE,std::function<void(const SDL_Event& event)>> callbackActions;

        bool pendingDelete = false;

        // мышка в его пределах
        bool isHovered = false;

        Uint64 mouseClickTime = 0; 
        
        // Время в миллисекундах для быстрого клика
        const Uint64 doubleClickDelay = 250;

        void raiseChildren(Widget* widget);
        void setZ(uint value);          // private чтобы не нарушался порядок

        std::vector<std::shared_ptr<Widget>> getChildrenOrderZ();

        void doAction(EngineTypes::EVENT_TYPE, const SDL_Event& event);

    protected:
        virtual void onMouseEnter(const SDL_Event& event) {}
        virtual void onMouseLeave(const SDL_Event& event) {}
        virtual void onMouseButtonDown(const SDL_Event& event){}
        virtual void onMouseButtonUp(const SDL_Event& event){}
        virtual void onMouseClick(const SDL_Event& event){}

        virtual void onUpdate(float deltaTime){}

    public:
        Widget(Engine& engine, float x, float y, float w, float h);
        virtual ~Widget();

        template<typename T, typename... Args>
        std::shared_ptr<T> createChild(Args&&... args) {
            auto child = std::make_shared<T>(this->engine,std::forward<Args>(args)...);
            child->parent = this;//weak_from_this();
            children.push_back(child);
            raiseChildren(child.get());
            return child;
        }

        template <class... Args>
        std::string tr(std::string_view key, Args&&... args) const;

        bool isPendingDelete();

        void remove();
        void updateCleanup();

        void setTexture(const std::string &textureName);
        void setTexture(SDL_Texture *texture);
        SDL_Texture *getTexture();

        void setTextureAlphaMod(float alpha);
      
        void getAbsolutePosition(float& outX, float& outY) const;
        SDL_FRect getAbsoluteScalePosition() const;

        void show();
        void hide();

        void setX(float x) { this->x = x; }
        void setY(float y) { this->y = y; }
        void setWidth(float w) { this->width = w; }
        void setHeight(float h) { this->height = h; }

        void setSize(float w, float h);

        uint getZ(){return this->z;}

        void move(float x, float y);

        void setName(const std::string &name){this->name=name;}
        std::string getName(){return this->name;};

        void setUserData(const std::string &key,const std::string &value);
        std::string getUserData(const std::string &key,const std::string &default_value);

        void setActionHandler(bool value);

        SDL_FRect getRect();

        void raise();

        bool handleEvent(const SDL_Event& event);
        void update(float deltaTime);
        void render();

        Engine& getEngine();

        void addEventListener(EngineTypes::EVENT_TYPE type,std::function<void(const SDL_Event& event)> func);
};

template <class... Args>
inline std::string Widget::tr(std::string_view key, Args &&...args) const{
    const std::string fmt = this->engine.getLanguageManager().tr(key);
    return std::vformat(fmt, std::make_format_args(args...));        
}
