#include "pause_modal.h"

#include "engine/widgets/WImage.h"
#include "engine/widgets/WText.h"

#include "pause_modal/pause_modal_button.h"

PauseModal::PauseModal(Engine &engine) : Widget(engine, 0, 0, engine.getTemplateWidth(), engine.getTemplateHeight()){
    this->setTexture("images/px_16_16_fill_bg.png");

    auto panel = createChild<WImage>(420, 110, 440, 450);
    panel->setTexture("images/panels/panel_dialog_440x440.png");

    auto ribbon = createChild<WImage>(510, 68, 260, 90);
    ribbon->setTexture("images/panels/ribbon_pause.png");

    auto ribbon_title = createChild<WText>(0, 0);
    ribbon_title->setText(tr("Pause"),"fonts/Rubik-Black.ttf",48,{0xFF,0xFF,0xFF});
    ribbon_title->moveToCenter(510, 68, 260, 84);

    createChild<PauseModalButton>(460, 184, 360, 76, tr("Resume"),26,SDL_Color{0x4A,0x26,0xFF},"btn_primary_360x70_default.png",
        [this](){
            if (func_continue) func_continue();
        }
    );

    createChild<PauseModalButton>(460, 278, 360, 65, tr("Start over"),20,SDL_Color{0xFF,0xFF,0xFF},"btn_secondary_360x60_default.png",
        [this](){
            if (func_restart) func_restart();
        }
    );

    createChild<PauseModalButton>(460, 361, 360, 65, tr("Settings"),20,SDL_Color{0xFF,0xFF,0xFF},"btn_secondary_360x60_default.png",
        [this](){
            if (func_settings) func_settings();
        }
    );

    createChild<PauseModalButton>(460, 444, 360, 65, tr("Surrender and quit"),20,SDL_Color{0xFF,0xFF,0xFF},"btn_danger_360x60_default.png",
        [this](){
            if (func_exit) func_exit();
        }
    );

}

void PauseModal::onClick(std::function<void()> func_continue, std::function<void()> func_restart, std::function<void()> func_settings, std::function<void()> func_exit){
    this->func_continue = func_continue;
    this->func_restart = func_restart;
    this->func_settings = func_settings;
    this->func_exit = func_exit;
}

