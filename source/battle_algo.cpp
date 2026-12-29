#include "battle_algo.h"

#include <vector>
#include <random>

#include <SDL3/SDL_log.h>

// Сгенерировать флот на поле
std::vector<Ship> BattleAlgo::randomFleet(){
    std::vector<Ship> result;

    std::vector<Ship> garage_ships = {
        Ship(1,0,0,4,'h'),
        Ship(2,0,0,3,'h'),
        Ship(3,0,0,3,'h'),
        Ship(4,0,0,2,'h'),
        Ship(5,0,0,2,'h'),
        Ship(6,0,0,2,'h'),
        Ship(7,0,0,1,'h'),
        Ship(8,0,0,1,'h'),
        Ship(9,0,0,1,'h'),
        Ship(10,0,0,1,'h'),
    };

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> distPosBoard(0, 9);
    std::uniform_int_distribution<int> distDirect(0, 1);

    bool timeout_failed = true;

    while(timeout_failed){
        timeout_failed = false;
        result.clear();

        for (auto ship : garage_ships){
            int try_count = 0;
            while (true){
                ship.x = distPosBoard(gen);
                ship.y = distPosBoard(gen);
                ship.direction = distDirect(gen) ? 'h':'v';
                if (isValidPlace(result,ship)){
                    result.push_back(ship);
                    break;
                }

                if (try_count>100){
                    SDL_Log("randomFleet timeout");
                    timeout_failed = true;
                    break;
                }
                try_count++;
            }
            if (timeout_failed) break;
        }
    }

    return result;
}

// Можно ли поставить сюда корабль
bool BattleAlgo::isValidPlace(const std::vector<Ship>& ships, Ship newShip){
    constexpr int BOARD_SIZE = 10;

    // Проверка выхода за границы поля
    if (newShip.x < 0 || newShip.y < 0) return false;
    if (newShip.direction == 'h') {
        if (newShip.x + newShip.ndecks > BOARD_SIZE) return false;
        if (newShip.y >= BOARD_SIZE) return false;
    } else {
        if (newShip.x >= BOARD_SIZE) return false;
        if (newShip.y + newShip.ndecks > BOARD_SIZE) return false;
    }

    
    int x2_min = newShip.x - 1;
    int x2_max = newShip.x + (newShip.direction == 'h' ? newShip.ndecks : 1);
    int y2_min = newShip.y - 1;
    int y2_max = newShip.y + (newShip.direction == 'v' ? newShip.ndecks : 1);

    // Проверка пересечений и касаний с существующими кораблями
    for (const auto& ship : ships) {
        int x1_min = ship.x;
        int x1_max = ship.x + (ship.direction == 'h' ? (ship.ndecks) : 1) - 1;
        int y1_min = ship.y;
        int y1_max = ship.y + (ship.direction == 'v' ? (ship.ndecks) : 1) - 1;

        if (x1_min <= x2_max and x1_max >= x2_min and y1_min <= y2_max and y1_max >= y2_min) {
            return false;
        }
    }

    return true;
}
