#pragma once

#include <map>
#include <vector>

#include "ship.h"

class BattleAlgo {
    public:
        static std::vector<Ship> randomFleet();
        static bool isValidPlace(const std::vector<Ship>& ships, Ship newShip);
};