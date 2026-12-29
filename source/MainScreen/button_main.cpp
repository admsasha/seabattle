#include "button_main.h"

#include <format>

#include "engine/widgets/WText.h"

ButtonMain::ButtonMain(Engine &engine, float x, float y, const std::string &status,std::string text): Widget(engine, x,y, 240, 70){    
    setTexture(std::format("images/buttons/btn_primary_240x64_{}.png",status));

    auto label_text = createChild<WText>(0, 0);
    label_text->setCached(true);
    if (status == "default"){
        label_text->setText(text,"fonts/Rubik-ExtraBold.ttf",28,{0x4A,0x26,0x00});
    }else{
        label_text->setText(text,"fonts/Rubik-ExtraBold.ttf",24,{0x1F,0x33,0x48});
    }
    label_text->moveToCenter(0, 0, 240,64);
    label_text->setActionHandler(false);


    addEventListener(EngineTypes::EVENT_TYPE::EVENT_ON_CLICK,
        [this](const SDL_Event &event){
            if (func) func(event);
        }
    );
}

void ButtonMain::onClick(std::function<void(const SDL_Event &event)> func){
    this->func = func;
}
