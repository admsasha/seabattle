#include "AboutScreen.h"

#include "engine/widgets/WImage.h"
#include "engine/widgets/WText.h"
#include "button_back.h"
#include "app_config.h"

AboutScreen::AboutScreen(Engine& engine): Screen(engine) {
    soundEffect = std::make_shared<SoundEffect>(engine);

    
}

void AboutScreen::init() {
    std::string lang = engine.getLanguageManager().getLanguage();

    createChild<WImage>(-160, 0, 1600, 720,"backgrounds/bg_full.png");

    createChild<ButtonBack>(32,24,
    [this](){
        soundEffect->playBack();
        engine.changeScreen("main");
    });


    auto title = createChild<WImage>(240, 24, 800, 56);
    title->setTexture("images/text/"+lang+"/text_about_44.png");

    createChild<WImage>(70, 128, 700, 508, "images/panels/panel_blue_700x500.png");
    createChild<WImage>(98, 104, 150, 46, "images/panels/tab_150x46.png");

    auto rules_tab_label = createChild<WText>(98,104);
    rules_tab_label->setCached(true);
    rules_tab_label->setText(tr("Rules"),"fonts/Rubik-ExtraBold.ttf",22,{0xFF,0xFF,0xFF});
    rules_tab_label->moveToCenter(98, 104, 150, 46);

    std::vector rules = {
        tr("Each player has a fleet of 10 ships: one of 4 cells,\ntwo of 3 cells, three of 2 cells and four of 1 cell."),
        tr("Ships are placed in a straight line — horizontally or vertically — and\nmust not touch, not even at the corners."),
        tr("Players take turns firing at a cell on the opponent's\nboard."),
        tr("Hit — you shoot again. Miss — the turn passes to your\nopponent."),
        tr("When every cell of a ship is hit, it sinks and the cells around it are\nmarked automatically."),
        tr("The first to sink the entire enemy fleet wins.")
    };
    

    for (int i=0;i<rules.size();i++){
        createChild<WImage>(108, 172+i*72, 34, 34, "images/ui/circle_yellow_34.png");

        auto rule_num = createChild<WText>(108, 172+i*72);
        rule_num->setCached(true);
        rule_num->setText(std::to_string(i+1),"fonts/Rubik-Black.ttf",18,{0x4A,0x26,0xFF});
        rule_num->moveToCenter(108, 172+i*72, 34, 34);

        auto rule_text = createChild<WText>(156, 174+i*72);
        rule_text->setCached(true);
        rule_text->setText(rules.at(i),"fonts/Nunito-Bold.ttf",18,{0xFF,0xFF,0xFF});
    }

    createChild<WImage>(810, 128, 400, 508, "images/panels/panel_blue_400x500.png");
    createChild<WImage>(838, 104, 140, 46, "images/panels/tab_140x46.png");

    auto info_tab_label = createChild<WText>(838, 104);
    info_tab_label->setCached(true);
    info_tab_label->setText(tr("About"),"fonts/Rubik-ExtraBold.ttf",22,{0xFF,0xFF,0xFF});
    info_tab_label->moveToCenter(838, 104, 140, 46);

    createChild<WImage>(945, 186, 130, 130, "images/ui/circle_cream_130.png");
    createChild<WImage>(972, 213, 76, 76, "images/icons/icon_anchor_1E63C4_76.png");

    auto info_logo = createChild<WImage>(840, 336, 340, 60);
    info_logo->setTexture("images/logo/"+lang+"/logo_small.png");


    auto info_version = createChild<WText>(840, 412);
    info_version->setCached(true);
    info_version->setText(tr("Version")+" "+VERSION,"fonts/Nunito-ExtraBold.ttf",19,{0xFF,0xFF,0xFF});
    info_version->moveToCenter(840, 412, 340, 28);

    auto info_author = createChild<WText>(840, 446);
    info_author->setCached(true);
    info_author->setText(tr("Author")+": Alexander Danilov <dik@inbox.ru>","fonts/Nunito-Bold.ttf",18,{0xE3,0xF4,0xFF});
    info_author->moveToCenter(840, 446, 340, 28);

    auto info_author2 = createChild<WText>(840, 480);
    info_author2->setCached(true);
    info_author2->setText(tr("Designer")+": Vitaliy <churkin.vitaliy@mail.ru>","fonts/Nunito-Bold.ttf",18,{0xE3,0xF4,0xFF});
    info_author2->moveToCenter(840, 480, 340, 28);

}

void AboutScreen::onEnter(const ScreenParams &params){
    if (isFirstLoad){
        init();
        isFirstLoad = false;
    }
}
