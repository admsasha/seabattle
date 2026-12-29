#include "LoaderScreen.h"

#include <format>

#include "MainScreen/MainMenuScreen.h"
#include "AboutScreen/AboutScreen.h"
#include "PlacementShipScreen/PlacementShipScreen.h"
#include "BattleScreen/BattleScreen.h"
#include "SettingScreen/SettingScreen.h"
#include "ResultBattleScreen/ResultBattleScreen.h"
#include "engine/tools/Profiler.h"

LoaderScreen::LoaderScreen(Engine &engine): Screen(engine){
    gPr.start();
    init();
}

void LoaderScreen::init(){
    std::string lang = engine.getLanguageManager().getLanguage();

    createChild<WImage>(-160, 0, 1600, 720,"backgrounds/bg_full.png");

    auto btn_back = createChild<WImage>(260, 70, 760, 330, "images/logo/"+lang+"/logo_splash.png");
    auto progress_frame = createChild<WImage>(380, 470, 520, 34, "images/ui/progress_frame.png");
    progress_fill = createChild<WImage>(388, 478, 504, 18, "images/ui/progress_fill.png");
    progress_text = createChild<WText>(0,0);
}

void LoaderScreen::onUpdate(float deltaTime){
    Profiler pr;

    // Регистрируем экраны
    switch (process){
        case 1:
            pr.start();
            engine.registerScreen<MainScreen>("main");
            pr.stop("main");
            break;
        case 2:
            pr.start();
            engine.registerScreen<AboutScreen>("about");
            pr.stop("about");
            break;
        case 3:
            pr.start();
            engine.registerScreen<PlacementShipScreen>("placement");
            pr.stop("placement");
            break;
        case 4:
            pr.start();
            engine.registerScreen<BattleScreen>("battle");
            pr.stop("battle");
            break;
        case 5:
            pr.start();
            engine.registerScreen<SettingScreen>("setting");
            pr.stop("setting");
            break;
        case 6:
            pr.start();
            engine.registerScreen<ResultBattleScreen>("result");
            pr.stop("result");
            break;
    
        default:
            break;
    }

    int proc = 100*process/10;
    if (proc>100) proc=100;

    progress_fill->setWidth(504*proc/100);

    std::string str = engine.getLanguageManager().tr("Loading the fleet… {:02d}%");

    progress_text->setText(std::vformat(str, std::make_format_args(proc)),"fonts/Nunito-ExtraBold.ttf",20,{0xFF,0xFF,0xFF});
    progress_text->moveToCenter(340, 518, 600, 30);

    process++; 
    if (process>=10){
        gPr.stop("TOTAL");
        engine.changeScreen("main");
    }
}
