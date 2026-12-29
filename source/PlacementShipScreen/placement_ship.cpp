#include "placement_ship.h"

#include <format>


PlacementShip::PlacementShip(Engine &engine, float x, float y, char direction, int ndecks) : Widget(engine, x, y, 0, 0)
{
    setUserData("ndecks",std::to_string(ndecks));

    this->ndecks = ndecks;
    setDirection(direction);
}

void PlacementShip::refreshImage(){
    if (falsePlacement){
        setTexture(std::format("images/ships/ship_{}_{}_ghostbad_c44.png",ndecks,direction));
    }else{
        setTexture(std::format("images/ships/ship_{}_{}_normal_c44.png",ndecks,direction));
    }

    if (direction == 'h'){
        setSize(36*ndecks+7*(ndecks-1), 36);
    }else{
        setSize(36, 36*ndecks+7*(ndecks-1));
    }
}


void PlacementShip::setDirection(char direction){
    this->direction = direction;
    refreshImage();
}

char PlacementShip::getDirection(){
    return direction;
}

void PlacementShip::setFalsePlacement(bool value){
    falsePlacement=value;
    refreshImage();
}

Ship PlacementShip::toShip(){
    Ship result;

    result.id = std::stoi(getUserData("id","0"));
    result.x = std::stoi(getUserData("pos_x","0"));
    result.y = std::stoi(getUserData("pos_y","0"));
    result.ndecks = std::stoi(getUserData("ndecks","0"));
    result.direction = getDirection();
    
    return result;
}
