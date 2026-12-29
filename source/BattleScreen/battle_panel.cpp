#include "battle_panel.h"

#include <format>
#include <algorithm>

BattlePanel::BattlePanel(Engine &engine, float x, float y, std::string type ,const std::string &title) : Widget (engine,x,y, 0, 0){
    panelType = type;
    sizeCell = 32;

    std::shared_ptr<WImage> tab;

    if (type == "big"){
        sizeCell = 48;  // 698x80
        createChild<WImage>(0, 28, 566, 600, "images/panels/panel_active_566x592.png");
        tab = createChild<WImage>(183, 0, 200, 52, "images/panels/tab_200x52.png");
        createChild<WImage>(194, 8, 36, 36,"images/ui/circle_cream_36.png");
        createChild<WImage>(201, 15, 22, 22, "images/icons/icon_monitor_1E63C4_22.png");

        board = createChild<WImage>(56, 76, 480, 480);
        board->setTexture("images/board/board_c48.png");
    }else{
        sizeCell = 32;  // 82x222
        createChild<WImage>(0, 26, 400, 460,"images/panels/panel_blue_400x452.png");
        tab = createChild<WImage>(24, 0, 190, 52,"images/panels/tab_190x52.png");
        createChild<WImage>(35, 8, 36, 36,"images/ui/circle_cream_36.png");
        createChild<WImage>(42, 15, 22, 22,"images/icons/icon_anchor_1E63C4_22.png");

        board = createChild<WImage>(40, 100, 320, 320);
        board->setTexture("images/board/board_c32.png");
    }
    

    // событие на нажатие доски
    board->addEventListener(EngineTypes::EVENT_TYPE::EVENT_ON_CLICK,
        [this](const SDL_Event &event){
            if (funcOnClick) funcOnClick(event);
        }
    );

    std::string str{"ABCDEFGHIJ"};
    
    for (int i=0;i<10;i++){
        auto board_col_s = createChild<WText>(0, 0);
        board_col_s->setCached(true);
        board_col_s->setText(str.substr(i,1),"fonts/Rubik-ExtraBold.ttf",15,{0xFF,0xFF,0xFF});

        auto board_col_n = createChild<WText>(0, 0);
        board_col_n->setCached(true);
        board_col_n->setText(std::to_string(i+1),"fonts/Rubik-ExtraBold.ttf",14,{0xFF,0xFF,0xFF});

        if (panelType == "big"){
            board_col_s->moveToCenter(56+i*48, 52, 48, 20);
            board_col_n->moveToCenter(26, 76+i*48, 26, 48);
        }else{
            board_col_s->moveToCenter(40+i*32, 78, 32, 18);
            board_col_n->moveToCenter(10, 100+i*32, 26, 32);
        }
    }

    auto board_title = tab->createChild<WText>(54, 0);
    board_title->setCached(true);
    board_title->setText(title,"fonts/Rubik-ExtraBold.ttf",21,{0xFF,0xFF,0xFF});
    board_title->setY((52-board_title->getRect().h)/2);
}

void BattlePanel::clear(){
    for (auto &obj: listObjecs) obj->remove();
    listObjecs.clear();
    
    float sizeShip = 24;

    for (auto &ship: fleet){
        float width = sizeShip + sizeCell*(ship.direction == 'h' ? ship.ndecks-1 : 0);
        float height = sizeShip + sizeCell*(ship.direction == 'v' ? ship.ndecks-1 : 0);

        auto objShip = board->createChild<WImage>(4+ship.x*sizeCell, 4+ship.y*sizeCell, width, height);
        objShip->setTexture(std::format("images/ships/ship_{}_{}_normal_c32.png",ship.ndecks,ship.direction));
        objShip->setUserData("id",std::to_string(ship.id));
        objShip->setUserData("x",std::to_string(ship.x));
        objShip->setUserData("y",std::to_string(ship.y));

        listObjecs.push_back(objShip);
    }
}

// Добавить метку мимо
void BattlePanel::setMark(std::string_view mark,int x, int y){
    auto objMiss = board->createChild<WImage>(x*sizeCell, y*sizeCell, sizeCell, sizeCell);
    objMiss->setTexture(std::format("images/marks/mark_{}_c{}.png",mark,sizeCell));
    objMiss->setUserData("x",std::to_string(x));
    objMiss->setUserData("y",std::to_string(y));
    listObjecs.push_back(objMiss);
}

// Установить подбитый корабль
void BattlePanel::setDamagedShip(Ship ship){
    float sizeShip = (panelType == "big") ? 40:24 ;

    float width = sizeShip + sizeCell*(ship.direction == 'h' ? ship.ndecks-1 : 0);
    float height = sizeShip + sizeCell*(ship.direction == 'v' ? ship.ndecks-1 : 0);

    std::vector<SDL_Point> points = ship.getUsePoints();

    // удалить лишнии объекты
    listObjecs.remove_if([this,&points](const std::shared_ptr<Widget> &w){
        for (int i=0;i<points.size();i++){
            if (std::stoi(w->getUserData("x","-1"))==points.at(i).x and std::stoi(w->getUserData("y","-1"))==points.at(i).y){
                w->remove();
                return true;
            }
        }
        return false;
    });

    auto objShip = board->createChild<WImage>(4+ship.x*sizeCell, 4+ship.y*sizeCell, width, height);
    objShip->setTexture(std::format("images/ships/ship_{}_{}_sunk_c{}.png",ship.ndecks,ship.direction,sizeCell));
    objShip->setUserData("id",std::to_string(ship.id));
    listObjecs.push_back(objShip);

    // добавляем sunk
    for (auto &point: points){
        setMark("sunk",point.x,point.y);
    }

    // добавляем near вокруг него
    std::vector<SDL_Point> auras = ship.getAuraPoints();
    for (auto &point: auras){
        auto it = std::find_if(listObjecs.begin(),listObjecs.end(),
            [&point](const std::shared_ptr<Widget> &w){
                return (std::stoi(w->getUserData("x","-1"))==point.x and std::stoi(w->getUserData("y","-1"))==point.y);
            }
        );
        if (it == listObjecs.end()){
            setMark("near",point.x,point.y);
        }
    }

}

void BattlePanel::setFleet(std::vector<Ship> fleet){
    this->fleet = fleet;
}

void BattlePanel::onClick(std::function<void(const SDL_Event &event)> func){
    funcOnClick = func;
}

// Получить клетку по позиции координат
SDL_Point BattlePanel::getPoint(float point_x, float point_y){
    float board_offset_x = board.get()->getRect().x;
    float board_offset_y = board.get()->getRect().y;

    float rel_x = point_x - board_offset_x;
    float rel_y = point_y - board_offset_y;

    int col = rel_x / sizeCell;
    int row = rel_y / sizeCell;

    if (col < 0 || col >= 10 || row < 0 || row >= 10) {
        return SDL_Point{-1, -1};
    }

    return SDL_Point{col, row};
}