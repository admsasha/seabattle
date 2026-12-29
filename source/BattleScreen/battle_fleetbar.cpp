#include "battle_fleetbar.h"

#include <format>

BattleFleetBar::BattleFleetBar(Engine &engine, float x, float y) : Widget (engine,x,y, 0, 0){
    ships[1] = createChild<WImage>(0, 0, 88, 14, "images/ships/fleetbar_4_alive.png");
    ships[1]->setUserData("ndecks","4");

    ships[2] = createChild<WImage>(94, 0, 66, 14, "images/ships/fleetbar_3_alive.png");
    ships[2]->setUserData("ndecks","3");
    ships[3] = createChild<WImage>(166, 0, 66, 14, "images/ships/fleetbar_3_alive.png");
    ships[3]->setUserData("ndecks","3");

    ships[4] = createChild<WImage>(238, 0, 44, 14,"images/ships/fleetbar_2_alive.png");
    ships[4]->setUserData("ndecks","2");
    ships[5] = createChild<WImage>(288, 0, 44, 14, "images/ships/fleetbar_2_alive.png");
    ships[5]->setUserData("ndecks","2");
    ships[6] = createChild<WImage>(0, 20, 44, 14, "images/ships/fleetbar_2_alive.png");
    ships[6]->setUserData("ndecks","2");

    ships[7] = createChild<WImage>(50, 20, 22, 14, "images/ships/fleetbar_1_alive.png");
    ships[7]->setUserData("ndecks","1");
    ships[8] = createChild<WImage>(78, 20, 22, 14, "images/ships/fleetbar_1_alive.png");
    ships[8]->setUserData("ndecks","1");
    ships[9] = createChild<WImage>(106, 20, 22, 14, "images/ships/fleetbar_1_alive.png");
    ships[9]->setUserData("ndecks","1");
    ships[10] = createChild<WImage>(134, 20, 22, 14, "images/ships/fleetbar_1_alive.png");
    ships[10]->setUserData("ndecks","1");
}

void BattleFleetBar::clear(){
    for (auto &ship : ships){
        ship.second->setTexture(std::format("images/ships/fleetbar_{}_alive.png",ship.second->getUserData("ndecks","")));
    }
}

// Пометить как "sunk"
void BattleFleetBar::setSunk(int index){
    ships[index]->setTexture(std::format("images/ships/fleetbar_{}_sunk.png",ships[index]->getUserData("ndecks","")));
}
