#include "PlacementShipScreen.h"

#include <format>

#include "fleet_info.h"
#include "board_panel.h"
#include "placement_button.h"
#include "confirm_leave.h"
#include "battle_algo.h"
#include "placement_ship.h"
#include "button_back.h"

PlacementShipScreen::PlacementShipScreen(Engine &engine) : Screen(engine){
    soundEffect = std::make_shared<SoundEffect>(engine);

    init();
}

void PlacementShipScreen::init() {
    std::string lang = engine.getLanguageManager().getLanguage();

    createChild<WImage>(-160, 0, 1600, 720,"backgrounds/bg_full.png");

    createChild<ButtonBack>(32,24,
        [this](){
            soundEffect->playClick();
            confirmLeave->raise();
            confirmLeave->show();
        }
    );


    auto title = createChild<WImage>(240, 24, 800, 60);
    title->setTexture("images/text/"+lang+"/text_place_your_ships_40.png");

    auto hint = createChild<WText>(240, 76);
    hint->setCached(true);
    hint->setText(tr("Drag a ship onto the board · double-tap to rotate"),"fonts/Nunito-ExtraBold.ttf",17,{0xE3,0xF4,0xFF});
    hint->moveToCenter(240, 76, 800, 24);

    board_panel = createChild<BoardPanel>(64,124);   
    

    auto fleet_panel = createChild<WImage>(660, 124, 556, 326);
    fleet_panel->setTexture("images/panels/panel_blue_556x318.png");

    auto fleet_tab = createChild<WImage>(688, 100, 160, 46);
    fleet_tab->setTexture("images/panels/tab_160x46.png");
    auto fleet_tab_label = createChild<WText>(660, 474);
    fleet_tab_label->setCached(true);
    fleet_tab_label->setText(tr("Your fleet"),"fonts/Rubik-ExtraBold.ttf",22,{0xFF,0xFF,0xFF});
    fleet_tab_label->moveToCenter(688, 100, 160, 46);  

    // fleet_tab
    fleet_row[4] = createChild<FleetInfo>(694,175,4);
    fleet_row[3] = createChild<FleetInfo>(694,237,3);
    fleet_row[2] = createChild<FleetInfo>(694,299,2);
    fleet_row[1] = createChild<FleetInfo>(694,361,1);


    // кнопки
    //auto btn_rotate = createChild<PlacementButton>(660, 474, "rotate","Повернуть");
    //btn_rotate->onClick([this](const SDL_Event& event){
    //});

    auto btn_random = createChild<PlacementButton>(850, 474, "shuffle",tr("Random"));
    btn_random->onClick([this](const SDL_Event& event){
        soundEffect->playClick();
        randomPlacementFleet();
    });
    auto btn_clear = createChild<PlacementButton>(1040, 474, "trash",tr("Clear"));
    btn_clear->onClick([this](const SDL_Event& event){
        soundEffect->playClick();
        clearPlacementFleet();
    });


    btn_battle = createChild<WImage>(916, 562, 300, 82);
    btn_battle->setTexture("images/buttons/btn_primary_300x76_disabled.png");
    btn_battle_label = createChild<WText>(1040, 474);
    btn_battle_label->setCached(true);
    btn_battle_label->setText("","fonts/Rubik-Black.ttf",32,{0x1F,0x33,0x48});  // В бой!
    btn_battle_label->moveToCenter(916, 562, 300, 76);
    btn_battle->addEventListener(EngineTypes::EVENT_TYPE::EVENT_ON_CLICK,
        [this](const SDL_Event& event){
            goBattle();
        }
    );
    btn_battle_label->addEventListener(EngineTypes::EVENT_TYPE::EVENT_ON_CLICK,
        [this](const SDL_Event& event){
            goBattle();
        }
    );


    // "Расставлено X из 10"
    placed_count = createChild<WText>(660, 562);
    placed_count->setCached(true);


    // создаем флот
    initFleet();


    confirmLeave = createChild<ConfirmLeave>();
    confirmLeave->onClick(
        [this](){
            soundEffect->playClick();
            confirmLeave->hide();
        },
        [this](){
            soundEffect->playClick();
            engine.changeScreen("main");
        }
    );
    confirmLeave->hide();

}

void PlacementShipScreen::onMouseMotion(const SDL_Event &event){
    if (selectShip){
        SDL_FPoint mousePoint = engine.getMousePointFromEvent(event);
        
        SDL_FRect rect =selectShip->getRect();
        selectShip->setX(rect.x+ (mousePoint.x-mouseStartX)*engine.scale());
        selectShip->setY(rect.y+ (mousePoint.y-mouseStartY)*engine.scale());

        mouseStartX = mousePoint.x;
        mouseStartY = mousePoint.y;
    }
}

void PlacementShipScreen::onMouseButtonUp(const SDL_Event &event){
    if (selectShip){
        SDL_FRect rect = selectShip->getRect();
        std::string ndecks = selectShip->getUserData("ndecks","");
        if (ndecks == "") return;
        
        SDL_Point point = board_panel->getPoint(rect.x-board_panel->getRect().x,rect.y-board_panel->getRect().y);
        if (point.x==-1 or point.y==-1){
            selectShip->move(694, 182+62*(4-std::stoi(ndecks)));
            selectShip->setUserData("pos_x","");
            selectShip->setUserData("pos_y","");
            selectShip->setDirection('h');
            selectShip->setFalsePlacement(false);
            selectShip=nullptr;
            recalcFleetInfo();
            return;
        }

        soundEffect->playShipPlace();

        selectShip->setUserData("pos_x",std::to_string(point.x));
        selectShip->setUserData("pos_y",std::to_string(point.y));
        SDL_Log("point %ix%i",point.x,point.y);

        SDL_FPoint p = board_panel->getPositionPoint(point.x,point.y);

        selectShip->move(3.5f+board_panel->getRect().x+p.x,3.5f+board_panel->getRect().y+p.y);
        recalcFleetInfo();
    }

    selectShip=nullptr;
}

void PlacementShipScreen::onEnter(const ScreenParams &params){
    confirmLeave->hide();
    clearPlacementFleet();
}

void PlacementShipScreen::initFleet(){
    // 4
    createShip(1,4);

    // 3
    createShip(2,3);
    createShip(3,3);

    // 2
    createShip(4,2);
    createShip(5,2);
    createShip(6,2);

    // 1
    createShip(7,1);
    createShip(8,1);
    createShip(9,1);
    createShip(10,1);
}

void PlacementShipScreen::createShip(int id, int ndecks){
    auto ship = createChild<PlacementShip>(694, 182,'h',ndecks);
    ship->setUserData("ndecks",std::to_string(ndecks));
    ship->setUserData("id",std::to_string(id));

    ship->addEventListener(EngineTypes::EVENT_TYPE::EVENT_FINGER_DOWN,
        [this,ship](const SDL_Event &event){
            SDL_FPoint mousePoint = engine.getMousePointFromEvent(event);
            soundEffect->playShipPickup();
            this->selectShip = ship.get();
            this->selectShip->raise();
            mouseStartX = mousePoint.x;
            mouseStartY = mousePoint.y;
        }
    );
    ship->addEventListener(EngineTypes::EVENT_TYPE::EVENT_ON_CLICK,
        [this,ship](const SDL_Event &event){
            if (event.button.clicks==2){
                if (ship->getUserData("pos_x","") != ""){
                    this->selectShip = nullptr;
                    if (ship->getDirection() == 'h'){
                        ship->setDirection('v');
                    }else{
                        ship->setDirection('h');
                    }
                    recalcFleetInfo();
                }
            }
        }
    );

    listShips.push_back(ship);
}

// Очистить растановку флота
void PlacementShipScreen::clearPlacementFleet(){
    for (const auto &ship:listShips){
        std::string ndecks = ship->getUserData("ndecks","");
        ship->move(694, 182+62*(4-std::stoi(ndecks)));
        ship->setUserData("pos_x","");
        ship->setUserData("pos_y","");
        ship->setDirection('h');
    }

    recalcFleetInfo();
}

// Раставить случайным образом
void PlacementShipScreen::randomPlacementFleet(){
    std::vector<Ship> ships = BattleAlgo::randomFleet();

    for (const auto &s : ships){
        for (const auto &ship:listShips){
            int id = std::stoi(ship->getUserData("id","0"));            
            if (id!=s.id) continue;

            std::string ndecks = ship->getUserData("ndecks","");

            SDL_FPoint p = board_panel->getPositionPoint(s.x,s.y);
            ship->move(3.5f+board_panel->getRect().x+p.x,3.5f+board_panel->getRect().y+p.y);
            ship->setDirection(s.direction);
            
            ship->setUserData("pos_x",std::to_string(s.x));
            ship->setUserData("pos_y",std::to_string(s.y));
        }
    }

    recalcFleetInfo();
}

// пересчитать позиции кораблей (пометить количество в FleetInfo)
void PlacementShipScreen::recalcFleetInfo(){
    std::map<int,int> counter = {{4,0},{3,0},{2,0},{1,0}};
    int all_count=10;
    bool badPlacement = false;
    
    std::vector<Ship> listPlacementShips;

    for (const auto &ship:listShips){
        if (ship->getUserData("pos_x","")!=""){
            listPlacementShips.push_back(ship->toShip());
        }
    }

    for (const auto &ship:listShips){
        if (ship->getUserData("pos_x","")==""){
            std::string ndecks = ship->getUserData("ndecks","");
            counter[std::stoi(ndecks)]++;
            all_count--;
        }else{
            auto test_ship = ship->toShip();
            auto tmp = listPlacementShips;
            std::erase_if(tmp,[this,&test_ship](auto &item){return item.id==test_ship.id;});

            if (!BattleAlgo::isValidPlace(tmp,test_ship)){
                badPlacement = true;
                ship->setFalsePlacement(true);
            }else{
                ship->setFalsePlacement(false);
            }
        }
    }

    

    for (int i=1;i<5;i++){
        fleet_row[i]->setCount(counter[i]);
    }

    placed_count->setText(tr("Placed {} of 10",all_count));

    if (all_count==10 and badPlacement==false){
        btn_battle->setTexture("images/buttons/btn_primary_300x76_default.png");
        btn_battle_label->setText(tr("Battle!"),"fonts/Rubik-Black.ttf",32,{0x4A,0x26,0x00});
        btn_battle_label->moveToCenter(916, 562, 300, 76);
        isCanGoInBattle = true;
    }else{
        btn_battle->setTexture("images/buttons/btn_primary_300x76_disabled.png");
        btn_battle_label->setText(tr("Battle!"),"fonts/Rubik-Black.ttf",32,{0x1F,0x33,0x48});
        btn_battle_label->moveToCenter(916, 562, 300, 76);
        isCanGoInBattle = false;
    }
}

// Перейти в игру боя
void PlacementShipScreen::goBattle(){
    if (!isCanGoInBattle) return;

    soundEffect->playClick();

    ScreenParams params;

    std::map<std::string,int> counter = {{"4",1},{"3",1},{"2",1},{"1",1}};

    for (const auto &ship:listShips){
        std::string id = ship->getUserData("id","");
        std::string ndecks = ship->getUserData("ndecks","");
        std::string pos_x = ship->getUserData("pos_x","");
        std::string pos_y = ship->getUserData("pos_y","");
        char d = ship->getDirection();

        params[std::format("{}_{}",ndecks,counter[ndecks])] = std::format("{}_{}_{}_{}_{}",id,pos_x,pos_y,ndecks,d);
        counter[ndecks]++;
    }

    params["type"] = "new_game";

    engine.changeScreen("battle",params);
}
