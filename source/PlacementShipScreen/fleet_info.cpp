#include "fleet_info.h"

#include <format>

#include "engine/widgets/WImage.h"
#include "engine/widgets/WText.h"

FleetInfo::FleetInfo(Engine &engine, float x, float y, int row) : Widget (engine,x,y,488,48){
    fleet_ship = createChild<WImage>(0, 7, 36*row, 36);
    fleet_ship->setTexture(std::format("images/ships/garage_ship_{}.png",row));
    fleet_ship->setTextureAlphaMod(0.5f);

    fleet_ship_label = createChild<WText>(206, 0);
    fleet_ship_label->setCached(true);
    fleet_ship_label->setText(tr("{}-deck ship",row),"fonts/Rubik-Bold.ttf",21,{0xFF,0xFF,0xFF});
    fleet_ship_label->moveToCenter(206, 0, 150, 48);

    fleet_chip = createChild<WImage>(370, 7, 118, 34);
    fleet_chip->setTexture("images/ui/chip_yellow_118x34.png");

    fleet_chip_label = createChild<WText>(370, 7);
    fleet_chip_label->setCached(true);
    fleet_chip_label->setText(tr("{} left",count),"fonts/Nunito-ExtraBold.ttf",17,{0x4A,0x26,0x00});
    fleet_chip_label->moveToCenter(370, 7, 118, 34);

    fleet_ship->addEventListener(EngineTypes::EVENT_TYPE::EVENT_FINGER_DOWN,
    [this](const SDL_Event &event){
        if (func) func(event);
    });
}

void FleetInfo::setCount(int value){
    count = value;

    std::string str_fmt = getEngine().getLanguageManager().tr("{} left");
    std::string str_left = std::vformat(str_fmt, std::make_format_args(count));


    fleet_chip_label->setText(str_left,"fonts/Nunito-ExtraBold.ttf",17,{0x4A,0x26,0x00});
    fleet_chip->setTexture("images/ui/chip_yellow_118x34.png");

    if (count==0){
        fleet_chip->setTexture("images/ui/chip_green_118x34.png");
        fleet_chip_label->setText(getEngine().getLanguageManager().tr("done"),"fonts/Nunito-ExtraBold.ttf",17,{0xFF,0xFF,0xFF});
    }

}

void FleetInfo::onClick(std::function<void(const SDL_Event &event)> func){
    this->func=func;
}
