#include "confirm_surrender_modal.h"

#include "BattleScreen/pause_modal/pause_modal_button.h"

ConfirmSurrenderModal::ConfirmSurrenderModal(Engine &engine, float x, float y)  : Widget(engine, 0, 0, engine.getTemplateWidth(), engine.getTemplateHeight()){
    std::string lang = engine.getLanguageManager().getLanguage();

    createChild<WImage>(-160, 0, 1600, 720,"images/px_16_16_fill_bg.png");

    createChild<WImage>(380, 170, 520, 330,"images/panels/panel_dialog_520x320.png");
    createChild<WImage>(592, 122, 96, 102, "images/buttons/btn_danger_round_96_default.png");
    createChild<WImage>(614, 144, 52,  52, "images/icons/icon_alert_FFFFFF_52.png");
    
    createChild<WImage>(400, 236, 480, 50, "images/text/"+lang+"/text_surrender_42.png");

    auto ribbon_title = createChild<WText>(0, 0);
    ribbon_title->setText(tr("The battle will end and count as a loss."),"fonts/Nunito-Bold.ttf",20,{0xE3,0xF4,0xFF});
    ribbon_title->moveToCenter(420, 294, 440, 60);


    createChild<PauseModalButton>(432, 382, 200, 70, tr("Cancel"),23,SDL_Color{0xFF,0xFF,0xFF},"btn_secondary_200x64_default.png",
        [this](){
            if (func_cancel) func_cancel();
        }
    );

    createChild<PauseModalButton>(648, 382, 200, 70, tr("Surrender"),23,SDL_Color{0xFF,0xFF,0xFF},"buttons/btn_danger_200x64_default.png",
        [this](){
            if (func_confirm) func_confirm();
        }
    );

}

void ConfirmSurrenderModal::onClick(std::function<void()> func_cancel, std::function<void()> func_confirm){
    this->func_cancel = func_cancel;
    this->func_confirm = func_confirm;
}
