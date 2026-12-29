#include "placement_button.h"

#include <format>

#include "engine/widgets/WImage.h"

PlacementButton::PlacementButton(Engine &engine, float x, float y, const std::string &icon, const std::string &text) : Widget (engine,x,y,176, 63){
    setTexture("images/buttons/btn_secondary_176x58_default.png");
    addEventListener(EngineTypes::EVENT_TYPE::EVENT_ON_CLICK,
    [this](const SDL_Event &event){
        func(event);
    });

    auto btn_icon = createChild<WImage>(14, 19, 21, 21);
    btn_icon->setTexture(std::format("images/icons/icon_{}_FFFFFF_22.png",icon));
    btn_icon->setActionHandler(false);

    auto btn_label = createChild<WText>(0,0);
    btn_label->setCached(true);
    btn_label->setText(text,"fonts/Nunito-ExtraBold.ttf",18,{0xFF,0xFF,0xFF});
    btn_label->moveToCenter(0, 0, 176, 58);
    btn_label->setActionHandler(false);

}

void PlacementButton::onClick(std::function<void(const SDL_Event &event)> func){
    this->func = func;
}
