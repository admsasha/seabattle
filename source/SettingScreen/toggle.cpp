#include "toggle.h"

Toggle::Toggle(Engine & engine, float x, float y) : Widget (engine,x,y,88,46) {
    setTexture("images/ui/toggle_on.png");
    addEventListener(EngineTypes::EVENT_TYPE::EVENT_ON_CLICK,
        [this](const SDL_Event &event){
            if (func) func();
        }
    );
}

void Toggle::setToggle(bool status){
    this->status = status;
    if (this->status){
        setTexture("images/ui/toggle_on.png");
    }else{
        setTexture("images/ui/toggle_off.png");
    }
}

bool Toggle::getStatus(){
    return status;
}

void Toggle::onClick(std::function<void()> func){
    this->func = func;
}
