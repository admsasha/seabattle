#include "button_back.h"

ButtonBack::ButtonBack(Engine &engine, float x, float y, std::function<void()> func) : Widget (engine,x,y,60,65) {    
    this->func = func;

    setTexture("images/buttons/btn_secondary_round_60_default.png");
    addEventListener(EngineTypes::EVENT_TYPE::EVENT_ON_CLICK,
        [this](const SDL_Event& event){
            if (this->func) this->func();
        }
    );

    auto img = createChild<WImage>(16, 16, 28, 28,"images/icons/icon_back_FFFFFF_28.png");
    img->setActionHandler(false);
}