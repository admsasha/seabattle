#include "ResultBattleScreen.h"

#include <format>

#include "BattleScreen/pause_modal/pause_modal_button.h"


ResultBattleScreen::ResultBattleScreen(Engine &engine): Screen(engine) {
    init();
}

void ResultBattleScreen::init(){
    std::string lang = engine.getLanguageManager().getLanguage();

    createChild<WImage>(-160, 0, 1600, 720,"backgrounds/bg_full.png");    

    createChild<WImage>(340, 165, 600, 400, "images/panels/panel_dialog_600x390.png");

    ribbon = createChild<WImage>(410, 107, 460, 125, "images/panels/ribbon_win.png");
    logo = createChild<WImage>(410, 107, 460, 118, "images/text/"+lang+"/text_victory_72.png");

    subtitle = createChild<WText>(0, 0);
    subtitle->setCached(true);
    subtitle->setText(tr("The enemy fleet has been sunk"),"fonts/Rubik-Bold.ttf",24,{0xE3,0xF4,0xFF});
    subtitle->moveToCenter(380,262, 520, 32);

    // stat1
    createChild<WImage>(390, 316, 156, 92, "images/ui/tile_156x92.png");
    
    stat1_value = createChild<WText>(0, 0);
    stat1_value->setText("","fonts/Nunito-ExtraBold.ttf",34,{0x1E,0x3A,0x5F});
    stat1_value->moveToCenter(390, 324, 156, 42);

    auto stat1_label = createChild<WText>(0, 0);
    stat1_label->setCached(true);
    stat1_label->setText(tr("shots"),"fonts/Nunito-ExtraBold.ttf",16,{0x4A,0x5D,0x75});
    stat1_label->moveToCenter(390, 368, 156, 26);

    // stat2
    createChild<WImage>(562, 316, 156, 92, "images/ui/tile_156x92.png");
    
    stat2_value = createChild<WText>(0, 0);
    stat2_value->setText("","fonts/Nunito-ExtraBold.ttf",34,{0x1E,0x3A,0x5F});
    stat2_value->moveToCenter(562, 324, 156, 42);

    auto stat2_label = createChild<WText>(0, 0);
    stat2_label->setText(tr("accuracy"),"fonts/Nunito-ExtraBold.ttf",16,{0x4A,0x5D,0x75});
    stat2_label->moveToCenter(562, 368, 156, 26);


    // stat3
    createChild<WImage>(734, 316, 156, 92, "images/ui/tile_156x92.png");
    
    stat3_value = createChild<WText>(0, 0);
    stat3_value->setText("","fonts/Nunito-ExtraBold.ttf",34,{0x1E,0x3A,0x5F});
    stat3_value->moveToCenter(734, 324, 156, 42);

    auto stat3_label = createChild<WText>(0, 0);
    stat3_label->setText(tr("time"),"fonts/Nunito-ExtraBold.ttf",16,{0x4A,0x5D,0x75});
    stat3_label->moveToCenter(734, 368, 156, 26);


    createChild<PauseModalButton>(391, 440, 240, 74, tr("Play again"),26,SDL_Color{0x4A,0x26,0x00},"btn_primary_240x68_default.png",
        [this](){
            ScreenParams params;
            params["type"] = "restart";
            engine.changeScreen("battle",params);
        }
    );

    createChild<PauseModalButton>(649, 440, 240, 74, tr("Menu"),26,SDL_Color{0xFF,0xFF,0xFF},"btn_secondary_240x68_default.png",
        [this](){
            engine.changeScreen("main");
        }
    );

}

void ResultBattleScreen::onEnter(const ScreenParams &params){
    std::string type = std::get<std::string>(params.at("type"));
    int count_turn = std::get<int>(params.at("count_turn"));
    int timer = std::get<int>(params.at("timer"));

    int m = timer/60;
    int s = timer - m*60;

    int all_hit = 4+3+3+2+2+2+1+1+1+1;  // 20
    int accuracy = 100 - (100 * (count_turn-all_hit) /  (100-all_hit));

    stat1_value->setText(std::to_string(count_turn));
    stat1_value->moveToCenter(390, 324, 156, 42);

    stat2_value->setText(std::format("{}%",accuracy));
    stat2_value->moveToCenter(562, 324, 156, 42);

    stat3_value->setText(std::format("{:02d}:{:02d}",m,s));
    stat3_value->moveToCenter(734, 324, 156, 42);

    setResult(type);
}

void ResultBattleScreen::setResult(std::string_view result){
    std::string lang = engine.getLanguageManager().getLanguage();

    if (result == "win"){
        ribbon->setTexture("images/panels/ribbon_win.png");
        logo->setTexture("images/text/"+lang+"/text_victory_72.png");

        subtitle->setText(tr("The enemy fleet has been sunk"),"fonts/Rubik-Bold.ttf",24,{0xE3,0xF4,0xFF});
        subtitle->moveToCenter(380,262, 520, 32);
    }else{
        ribbon->setTexture("images/panels/ribbon_lose.png");
        logo->setTexture("images/text/"+lang+"/text_defeat_62.png");

        subtitle->setText(tr("Your fleet has been sunk. Try again!"),"fonts/Rubik-Bold.ttf",24,{0xE3,0xF4,0xFF});
        subtitle->moveToCenter(380,262, 520, 32);
    }
}
