#include "BattleScreen.h"

#include <format>
#include <random>

#include "pause_modal.h"
#include "battle_algo.h"


BattleScreen::BattleScreen(Engine &engine) : Screen(engine){
    soundEffect = std::make_shared<SoundEffect>(engine);
    init();
}

void BattleScreen::init() {
    createChild<WImage>(-160, 0, 1600, 720,"backgrounds/bg_full.png");

    auto btn_back = createChild<WImage>(32 , 24 , 60 , 65);
    btn_back->setTexture("images/buttons/btn_secondary_round_60_default.png");
    btn_back->addEventListener(EngineTypes::EVENT_TYPE::EVENT_ON_CLICK,
        [this](const SDL_Event& event){
            soundEffect->playClick();
            pauseModal->show();
        }
    );
    auto btn_back_icon = createChild<WImage>(49, 41, 26, 26);
    btn_back_icon->setTexture("images/icons/icon_pause_FFFFFF_26.png");
    btn_back_icon->addEventListener(EngineTypes::EVENT_TYPE::EVENT_ON_CLICK,
        [this](const SDL_Event& event){
            soundEffect->playClick();
            pauseModal->show();
        }
    );


    labelWhoseTurn = createChild<LabelWhoseTurn>(132, 108);


    me_panel = createChild<BattlePanel>(82, 222, "my",tr("Your fleet"));
    me_fleetbar = createChild<BattleFleetBar>(122, 656);


    enemy_panel = createChild<BattlePanel>(698, 80, "big",tr("Computer"));
    enemy_panel->onClick(
        [this](const SDL_Event& event){
            turn(event);
        }
    );
    enemy_fleetbar = createChild<BattleFleetBar>(754, 648);

    auto vs = createChild<WImage>(548, 330, 84, 90);
    vs->setTexture("images/buttons/btn_primary_round_84_default.png");
    auto vs_label = createChild<WText>(0, 0);
    vs_label->setText("VS","fonts/Rubik-Black.ttf",30,{0x4A,0x26,0x00});
    vs_label->moveToCenter(548, 330, 84, 84);

    turn_arrow = createChild<WImage>(560, 438, 60, 36);
    turn_arrow->setTexture("images/ui/arrow_right.png");


    pauseModal = createChild<PauseModal>();
    pauseModal->onClick(
        [this](){   // Продолжить
            soundEffect->playClick();
            pauseModal->hide();
        },
        [this](){   // Рестарт
            pauseModal->hide();
            soundEffect->playClick();
            confirmRestartModal->show();
        },
        [this](){   // Настройки
            soundEffect->playClick();
            pauseModal->hide();
            ScreenParams params;
            params["return_url"] = "return_battle";
            engine.changeScreen("setting",params);
        },
        [this](){   // выйти
            soundEffect->playClick();
            engine.changeScreen("main");
        }
    );    
    pauseModal->hide();

    confirmRestartModal = createChild<ConfirmRestartModal>();
    confirmRestartModal->onClick(
        [this](){
            soundEffect->playClick();
            confirmRestartModal->hide();
        },
        [this](){
            soundEffect->playClick();
            confirmRestartModal->hide();
            engine.changeScreen("placement");
        }
    );
    confirmRestartModal->hide();

    timer1 = createChild<WTimer>();
    timer1->setTimer(1000,[this](){
        turn_enemy();
    });

}

void BattleScreen::onEnter(const ScreenParams &params){
    std::string type = std::get<std::string>(params.at("type"));

    pauseModal->hide();
    confirmRestartModal->hide();

    if (type == "return"){
        return;
    }

    if (type == "" or type == "new_game"){
        initMyFleet(params);
    }

    reloadGame();
}

void BattleScreen::setWalking(bool value){
    walking = value;

    if (walking){
        labelWhoseTurn->setWhoseTurn("me");
        turn_arrow->setTexture("images/ui/arrow_right.png");
    }else{
        labelWhoseTurn->setWhoseTurn("enemy");
        turn_arrow->setTexture("images/ui/arrow_left.png");
    }
}

void BattleScreen::reloadGame(){
    me_panel->clear();
    me_fleetbar->clear();
    enemy_panel->clear();
    enemy_fleetbar->clear();

    enemy_turns.clear();
    me_turns.clear();

    // сгенерировать вражеский флот
    enemyFleet = BattleAlgo::randomFleet();

    for (auto& ship : myFleet){
        ship.hit=0;
    }

    count_turn=0;
    start_time=SDL_GetTicks();
   
    setWalking(true);
}

void BattleScreen::initMyFleet(const ScreenParams &params){
    Ship ship;
    myFleet.clear();
    me_panel->clear();

    ship.from_string(std::get<std::string>(params.at("4_1")));
    myFleet.push_back(ship);

    ship.from_string(std::get<std::string>(params.at("3_1")));
    myFleet.push_back(ship);
    ship.from_string(std::get<std::string>(params.at("3_2")));
    myFleet.push_back(ship);

    ship.from_string(std::get<std::string>(params.at("2_1")));
    myFleet.push_back(ship);
    ship.from_string(std::get<std::string>(params.at("2_2")));
    myFleet.push_back(ship);
    ship.from_string(std::get<std::string>(params.at("2_3")));
    myFleet.push_back(ship);

    ship.from_string(std::get<std::string>(params.at("1_1")));
    myFleet.push_back(ship);
    ship.from_string(std::get<std::string>(params.at("1_2")));
    myFleet.push_back(ship);
    ship.from_string(std::get<std::string>(params.at("1_3")));
    myFleet.push_back(ship);
    ship.from_string(std::get<std::string>(params.at("1_4")));
    myFleet.push_back(ship);

    me_panel->setFleet(myFleet);
}

// Сделать ход
void BattleScreen::turn(const SDL_Event &event){
    if (!walking) return;

    auto mousePoint = engine.getMousePointFromEvent(event);   

    SDL_Point point = enemy_panel->getPoint(mousePoint.x-enemy_panel->getRect().x,mousePoint.y-enemy_panel->getRect().y);
    if (point.x==-1 or point.y==-1){
        return;
    }
    
    std::string key = std::format("{}_{}",point.x,point.y);

    if (me_turns.contains(key)) return;
    me_turns[key] = 1;

    soundEffect->playShot();
    SDL_Delay(180);

    bool another_turn = false;
    bool is_hit = false;
    for (auto& ship : enemyFleet){
        if (ship.isValidPoint(point.x,point.y)){
            enemy_panel->setMark("hit",point.x,point.y);
            ship.hit++;
            is_hit = true;
            another_turn = true;
            soundEffect->playHit();
            SDL_Delay(90);

            if (ship.hit>=ship.ndecks){
                enemy_panel->setDamagedShip(ship);
                enemy_fleetbar->setSunk(ship.id);
                another_turn = false;

                auto auras = ship.getAuraPoints();
                for (const auto &point: auras){
                    me_turns[std::format("{}_{}",point.x,point.y)] = 1;
                }

                soundEffect->playSunk();
                SDL_Delay(110);


                if (isEndGame(enemyFleet)){
                    soundEffect->playVictory();
                    showEndGame("win");
                    return;
                }
            }

            break;
        }
    }
    count_turn++;

    if (!is_hit){
        soundEffect->playMiss();
        enemy_panel->setMark("miss",point.x,point.y);
    }

    if (!another_turn){
        setWalking(false);
        timer1->start();
    }

}

// Код компьютера
void BattleScreen::turn_enemy(){
    timer1->stop();

    bool another_turn = false;

    SDL_Point p = brainBot.nextTurn(enemy_turns);
    int x = p.x;
    int y = p.y;

    std::string key = std::format("{}_{}",x,y);       

    soundEffect->playShot();
    SDL_Delay(180);

    bool is_hit = false;
    for (auto& ship : myFleet){
        if (ship.isValidPoint(x,y)){
            me_panel->setMark("hit",x,y);
            ship.hit++;
            is_hit = true;
            another_turn = true;
            soundEffect->playHit();
            SDL_Delay(90);

            enemy_turns[key] = 2;

            if (ship.hit>=ship.ndecks){
                me_panel->setDamagedShip(ship);
                me_fleetbar->setSunk(ship.id);

                another_turn = false;

                auto auras = ship.getAuraPoints();
                for (const auto &point: auras){
                    enemy_turns[std::format("{}_{}",point.x,point.y)] = 1;
                }

                soundEffect->playSunk();
                SDL_Delay(110);


                if (isEndGame(myFleet)){
                    soundEffect->playDefeat();
                    showEndGame("lose");
                    return;
                }
            }

            break;
        }
    }
    
    if (!is_hit){
        soundEffect->playMiss();
        me_panel->setMark("miss",x,y);
        enemy_turns[key] = 1;
    }


    if (!another_turn){
        setWalking(true);
    }else{
        setWalking(false);
        timer1->start();
    }

}

bool BattleScreen::isEndGame(const std::vector<Ship> &fleet){
    for (const auto &ship : fleet){
        if (ship.hit<ship.ndecks) return false;
    }
    return true;
}

// перейти в окно ResultBattleScreen
void BattleScreen::showEndGame(std::string_view type){
    ScreenParams params;
    params["type"] = std::string(type);
    params["count_turn"] = count_turn;
    params["timer"] = int((SDL_GetTicks()-start_time)/1000);

    engine.changeScreen("result",params);
}
