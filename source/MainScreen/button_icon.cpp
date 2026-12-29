#include "button_icon.h"

#include "engine/widgets/WImage.h"

ButtonIcon::ButtonIcon(Engine& engine,float x,float y, const std::string &icon_name): Widget(engine, x,y,64,69){
    auto background = createChild<WImage>(0, 0, 64, 69);
    background->setTexture("images/buttons/btn_secondary_round_64_default.png");
    
    auto icon = createChild<WImage>(17, 17, 30,30);
    icon->setTexture(icon_name);

    background->addEventListener(EngineTypes::EVENT_TYPE::EVENT_ON_CLICK,
        [this](const SDL_Event &event){
            if (func) this->func(event);
        }
    );
    icon->addEventListener(EngineTypes::EVENT_TYPE::EVENT_ON_CLICK,
        [this](const SDL_Event &event){
            if (func) this->func(event);
        }
    );
}

void ButtonIcon::onClick(std::function<void(const SDL_Event &event)> func){
    this->func = func;
}
