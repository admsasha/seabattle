#include "confirm_restart_modal.h"

#include "engine/widgets/WImage.h"
#include "engine/widgets/WText.h"

ConfirmRestartModal::ConfirmRestartModal(Engine &engine) : Widget (engine,0,0,engine.getTemplateWidth(),engine.getTemplateHeight()){
    std::string lang = engine.getLanguageManager().getLanguage();

    createChild<WImage>(-160, 0, 1600, 720,"images/px_16_16_fill_bg.png");

    auto panel = createChild<WImage>(380, 170, 520, 330);
    panel->setTexture("images/panels/panel_dialog_520x320.png");

    auto icon_circle = createChild<WImage>(592, 122, 96, 102);
    icon_circle->setTexture("images/buttons/btn_primary_round_96_default.png");

    auto icon_circle_icon = createChild<WImage>(614, 144, 52, 52);
    icon_circle_icon->setTexture("images/icons/icon_alert_4A2600_52.png");

    auto title = createChild<WImage>(400, 236, 480, 60);
    title->setTexture("images/text/"+lang+"/text_restart_42.png");

    auto text = createChild<WText>(0, 0);
    text->setText(tr("The current battle will count as a loss,\nand you'll return to ship placement."),"fonts/Nunito-Bold.ttf",20,{0xE3,0xF4,0xFF});
    text->moveToCenter(420, 294, 440, 60);    

    auto btn_cancel = createChild<WImage>(432, 382, 200, 70);
    btn_cancel->setTexture("images/buttons/btn_secondary_200x64_default.png");
    auto btn_cancel_label = createChild<WText>(0, 0);
    btn_cancel_label->setText(tr("Cancel"),"fonts/Rubik-ExtraBold.ttf",23,{0xFF,0xFF,0xFF});
    btn_cancel_label->moveToCenter(432, 382, 200, 64);
    btn_cancel_label->setActionHandler(false);
    btn_cancel->addEventListener(EngineTypes::EVENT_TYPE::EVENT_ON_CLICK,
        [this](const SDL_Event &event){
            if (func_cancel) this->func_cancel();
        }
    );

    auto btn_ok = createChild<WImage>(648, 382, 200, 70);
    btn_ok->setTexture("images/buttons/btn_danger_200x64_default.png");
    auto btn_ok_label = createChild<WText>(0, 0);
    btn_ok_label->setText(tr("Again"),"fonts/Rubik-ExtraBold.ttf",23,{0xFF,0xFF,0xFF});
    btn_ok_label->moveToCenter(648, 382, 200, 64);
    btn_ok_label->setActionHandler(false);
    btn_ok->addEventListener(EngineTypes::EVENT_TYPE::EVENT_ON_CLICK,
        [this](const SDL_Event &event){
            if (func_confirm) this->func_confirm();
        }
    );

}

void ConfirmRestartModal::onClick(std::function<void()> func_cancel, std::function<void()> func_confirm){
    this->func_cancel = func_cancel;
    this->func_confirm = func_confirm;
}
