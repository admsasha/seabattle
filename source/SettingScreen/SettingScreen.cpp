#include "SettingScreen.h"

#include <string>
#include <format>

#include "engine/widgets/WImage.h"
#include "engine/widgets/WText.h"
#include "button_back.h"

SettingScreen::SettingScreen(Engine &engine) : Screen(engine){
    char* prefPath = SDL_GetPrefPath("dansoft", "seabattle");
    std::string filename = std::format("{}/config.ini",prefPath);
    config = std::make_shared<IniConfig>(filename);
    SDL_free(prefPath);

    soundEffect = std::make_shared<SoundEffect>(engine);

    SDL_Log("config path: %s\n",filename.c_str());

    init();

    sound_toggle->setToggle(config->getValueInt("settings","sound",1));
    //music_toggle->setToggle(config->getValueInt("settings","music",1));
}

void SettingScreen::init(){
    std::string lang = engine.getLanguageManager().getLanguage();

    createChild<WImage>(-160, 0, 1600, 720,"backgrounds/bg_full.png");    
    createChild<ButtonBack>(32,24,[this](){goBack();});

    auto title = createChild<WImage>(240, 24, 800, 56);
    title->setTexture("images/text/"+lang+"/text_settings_44.png");

    auto panel = createChild<WImage>(290, 118, 700, 381);
    panel->setTexture("images/panels/panel_blue_700x373.png");

    // sound toggle
    auto sound_icon_bg = createChild<WImage>(330, 154, 48, 48);
    sound_icon_bg->setTexture("images/ui/circle_cream_48.png");

    auto sound_icon = createChild<WImage>(341, 165, 26, 26);
    sound_icon->setTexture("images/icons/icon_sound_1E63C4_26.png");

    auto sound_icon_label = createChild<WText>(0, 0);
    sound_icon_label->setText(tr("Sounds"),"fonts/Rubik-Bold.ttf",24,{0xFF,0xFF,0xFF});
    sound_icon_label->moveToStartCenter(396, 140, 300, 76);

    sound_toggle = createChild<Toggle>(866, 155);
    sound_toggle->onClick([this](){
        config->setValue("settings","sound",std::to_string(!sound_toggle->getStatus()));
        sound_toggle->setToggle(!sound_toggle->getStatus());
        soundEffect->playToggle();
    });

    /*
    // music toggle
    auto music_icon_bg = createChild<WImage>(330, 230, 48, 48);
    music_icon_bg->setTexture("images/ui/circle_cream_48.png");

    auto music_icon = createChild<WImage>(341, 241, 26, 26);
    music_icon->setTexture("images/icons/icon_music_1E63C4_26.png");

    auto music_icon_label = createChild<WText>(0, 0);
    music_icon_label->setText(tr("Music"),"fonts/Rubik-Bold.ttf",24,{0xFF,0xFF,0xFF});
    music_icon_label->moveToStartCenter(396, 216, 300, 76);

    music_toggle = createChild<Toggle>(866, 231);
    music_toggle->onClick([this](){
        config->setValue("settings","music",std::to_string(!music_toggle->getStatus()));
        music_toggle->setToggle(!music_toggle->getStatus());
        soundEffect->playToggle();
    });
    */
    
    
    /*
    // language toggle
    auto lang_icon_bg = createChild<WImage>(330, 308, 48, 48);
    lang_icon_bg->setTexture("images/ui/circle_cream_48.png");

    auto lang_icon = createChild<WImage>(341, 319, 26, 26);
    lang_icon->setTexture("images/icons/icon_globe_1E63C4_26.png");

    auto lang_icon_label = createChild<WText>(396, 294);
    lang_icon_label->setText("Язык","fonts/Rubik-Bold.ttf",24,{0xFF,0xFF,0xFF});

    auto lang_segment = createChild<WImage>(706, 307, 248, 50);
    lang_segment->setTexture("images/ui/segment_bg_248x50.png");

    auto lang_ru_selected = createChild<WImage>(710, 311, 120, 42);
    lang_ru_selected->setTexture("images/ui/segment_selected_120x42.png");

    auto lang_ru = createChild<WText>(0, 0);
    lang_ru->setText("Русский","fonts/Nunito-ExtraBold.ttf",18,{0x4A,0x26,0x00});
    lang_ru->moveToCenter(710, 311, 120, 42);

    auto lang_en = createChild<WText>(0, 0);
    lang_en->setText("English","fonts/Nunito-ExtraBold.ttf",18,{0xFF,0xFF,0xFF});
    lang_en->moveToCenter(830, 311, 120, 42);
    */

    

    /*
    auto btn_reset = createChild<WImage>(500, 398, 280, 61);
    btn_reset->setTexture("images/buttons/btn_danger_280x56_default.png");

    auto btn_reset_label = createChild<WText>(0, 0);
    btn_reset_label->setText("Сбросить статистику","fonts/Nunito-ExtraBold.ttf",19,{0xFF,0xFF,0xFF});
    btn_reset_label->moveToCenter(500, 398, 280, 56);
    */
}

void SettingScreen::onEnter(const ScreenParams &params){
    return_url = "";

    if (params.count("return_url")){
        return_url = std::get<std::string>(params.at("return_url"));
    }
}

void SettingScreen::goBack(){
    soundEffect->playBack();

    if (return_url == "return_battle"){
        ScreenParams p = {{"type","return"}};
        engine.changeScreen("battle",p);
        return;
    }
    
    engine.changeScreen("main");
}
