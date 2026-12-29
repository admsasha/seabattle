#include "pause_modal_button.h"

PauseModalButton::PauseModalButton(Engine &engine, float x, float y, float w, float h, const std::string &text, float ptsize, SDL_Color color, const std::string &image, std::function<void()> func) : Widget (engine,x,y, w, h){
    setTexture("images/buttons/"+image);

    auto btn_label = createChild<WText>(0, 0);
    btn_label->setCached(true);
    btn_label->setText(text,"fonts/Nunito-ExtraBold.ttf",ptsize,color);
    btn_label->moveToCenter(0,0,w,h-5);
    btn_label->setActionHandler(false);

    this->func = func;

    addEventListener(EngineTypes::EVENT_ON_CLICK,[this](const SDL_Event &event){this->func();});
}