#include "MainMenuScreen.h"

#include "engine/widgets/WImage.h"
#include "engine/widgets/WText.h"
#include "button_icon.h"
#include "button_main.h"
#include "app_config.h"

MainScreen::MainScreen(Engine &engine) : Screen(engine) {
    soundEffect = std::make_shared<SoundEffect>(engine);

    init();
}

void MainScreen::init(){
    std::string lang = engine.getLanguageManager().getLanguage();

    createChild<WImage>(-160, 0, 1600, 720,"backgrounds/bg_full.png");

    auto logo = createChild<WImage>(320.0f, 26.0f, 640.0f, 120.0f);
    logo->setTexture("images/logo/"+lang+"/logo_menu.png");

    auto panel_blue = createChild<WImage>(270+200, 190 , 340 , 368);
    panel_blue->setTexture("images/panels/panel_blue_340x360.png");

    auto circle_cream = createChild<WImage>(365+200, 228 ,150 ,150);
    circle_cream->setTexture("images/ui/circle_cream_150.png");

    auto icon_monitor = createChild<WImage>(398+200, 261, 84, 84);
    icon_monitor->setTexture("images/icons/icon_monitor_1E63C4_84.png");

    //auto panel_muted = createChild<WImage>(670, 190, 340, 368);
    //panel_muted->setTexture("images/panels/panel_muted_340x360.png");

    //auto circle_muted = createChild<WImage>(765, 228, 150, 150);
    //circle_muted->setTexture("images/ui/circle_muted_150.png");

    auto buttonSetting = createChild<ButtonIcon>(36, 620, "images/icons/icon_settings_FFFFFF_30.png");            
    buttonSetting->onClick(
        [this](const SDL_Event &event){
            soundEffect->playClick();
            engine.changeScreen("setting");
        }
    );

    // auto buttonStats = createChild<ButtonIcon>(116, 620, "images/icons/icon_stats_FFFFFF_30.png");
    // buttonStats->onClick(
    //     [this](const SDL_Event &event){
    //         engine.changeScreen("about");
    //     }
    // );

    //auto buttonAbout = createChild<ButtonIcon>(196, 620, "images/icons/icon_info_FFFFFF_30.png");
    auto buttonAbout = createChild<ButtonIcon>(116, 620, "images/icons/icon_info_FFFFFF_30.png");
    buttonAbout->onClick(
        [this](const SDL_Event &event){
            soundEffect->playClick();
            engine.changeScreen("about");
        }
    );

    auto buttonPlay = createChild<ButtonMain>(320+200, 468,"default",tr("Play"));
    buttonPlay->onClick(
        [this](const SDL_Event &event){
            soundEffect->playClick();
            engine.changeScreen("placement");
        }
    );
    auto versus_comp = createChild<WText>(0, 0);
    versus_comp->setText(tr("Versus\ncomputer"),"fonts/Rubik-ExtraBold.ttf",28*engine.scale(),{0xFF,0xFF,0xFF},{0,0,0},TextRenderMode::Blended,TTF_HorizontalAlignment::TTF_HORIZONTAL_ALIGN_CENTER);
    versus_comp->moveToCenter(294+200, 392, 292,64);


    /*
    auto buttonOnline = createChild<ButtonMain>(720, 468,"disabled","Скоро");
    buttonOnline->onClick(
        [this](const SDL_Event &event){
            
        }
    );
    auto text_online = createChild<WText>(694, 392);
    text_online->setText("Онлайн","fonts/Rubik-ExtraBold.ttf",28*engine.scale(),{0xFF,0xFF,0x00});
    text_online->moveToCenter(694,392,292,64);
    */            


    auto text_version = createChild<WText>(1044, 650);
    text_version->setText(std::format("v{}",VERSION),"fonts/Nunito-ExtraBold.ttf",16*engine.scale(),{0xCF,0xE8,0xFA});
    text_version->setX(engine.getTemplateWidth()-text_version->getRect().w-16);    
}
