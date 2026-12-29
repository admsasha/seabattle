#pragma once

#include <format>
#include <random>
#include <map>
#include <string>
#include <vector>

#include <SDL3/SDL.h>

class BrainBot {
    const int MISS = 1; // Мимо
    const int HIT = 2;  // Попадание


public:
    BrainBot(){

    }

    // stateOnField - текущий расклад на поле
    SDL_Point nextTurn(const std::map<std::string, int> &stateOnField){
        // подсчет подбитых короблей
        std::map<int,int> sunkShip = getSunkShip(stateOnField);

        std::vector<SDL_Point> variants;
        int max_score = 0;

        auto get = [&](int x, int y) {
            if (x < 0 || x >= 10 || y < 0 || y >= 10) return MISS;
            std::string key =  std::format("{}_{}",x,y);
            auto it = stateOnField.find(key);
            return (it != stateOnField.end()) ? it->second : 0;
        };


        int score = 0;
        for (int y=0;y<10;y++){
            for (int x=0;x<10;x++){
                if (get(x,y) !=0 ) continue;

                score = 0;

                // поиск уже подбитых рядом
                if (get(x+1,y) == HIT){                    
                    score += 1000 + getNullCell(x+2,y,"right",stateOnField)*10;
                    if (get(x+2,y) == HIT) score += 10000;
                }
                if (get(x,y+1) == HIT){
                    score += 1000 + getNullCell(x,y+2,"down",stateOnField)*10;
                    if (get(x,y+2) == HIT) score += 10000;
                }
                if (get(x-1,y) == HIT){
                    score += 1000 + getNullCell(x-2,y,"left",stateOnField)*10;
                    if (get(x-2,y) == HIT)score += 10000;
                }
                if (get(x,y-1) == HIT){
                    score += 1000 + getNullCell(x,y-2,"up",stateOnField)*10;
                    if (get(x,y-2) == HIT) score += 10000;
                }

                // если 4-х палубник еще не подбит, ищем его
                if (sunkShip[4]==0){
                    if (get(x-1,y) == 0 and get(x-2,y) == 0 and get(x-3,y) == 0){
                        score += 100;
                    }
                    if (get(x+1,y) == 0 and get(x+2,y) == 0 and get(x+3,y) == 0){
                        score += 100;
                    }
                    if (get(x,y-1) == 0 and get(x,y-2) == 0 and get(x,y-3) == 0){
                        score += 100;
                    }
                    if (get(x,y+1) == 0 and get(x,y+2) == 0 and get(x,y+3) == 0){
                        score += 100;
                    }
                }

                // если 4х-палубник нашли, ищем 3х
                if (sunkShip[4]==1 and sunkShip[3]!=2){
                    if (get(x-1,y) == 0 and get(x-2,y) == 0) score += 100;                    
                    if (get(x+1,y) == 0 and get(x+2,y) == 0) score += 100;                    
                    if (get(x,y-1) == 0 and get(x,y-2) == 0) score += 100;
                    if (get(x,y+1) == 0 and get(x,y+2) == 0) score += 100;
                }

                // если 4х-палубник нашли, и 3х-палубник нашли, ищем 2х
                if (sunkShip[4]==1 and sunkShip[3]==2 and sunkShip[2]!=3){
                    if (get(x-1,y) == 0) score += 100;                    
                    if (get(x+1,y) == 0) score += 100;                    
                    if (get(x,y-1) == 0) score += 100;
                    if (get(x,y+1) == 0) score += 100;
                }


                if (score>max_score){
                    max_score=score;
                    variants.clear();
                }

                if (score==max_score){
                    variants.push_back(SDL_Point{x,y});                
                }
            }
        }

        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<int> turn(0, variants.size()-1);

        return variants[turn(rd)];
    };


    // подсчет подтопленных кораблей
    // 1 - мимо
    // 2 - попадание
    std::map<int,int> getSunkShip(const std::map<std::string, int> &stateOnField){
        std::map<int, int> sunkShips = {{1, 0}, {2, 0}, {3, 0}, {4, 0}};

        auto get = [&](int x, int y) {
            if (x < 0 || x >= 10 || y < 0 || y >= 10) return MISS;
            std::string key =  std::format("{}_{}",x,y);
            auto it = stateOnField.find(key);
            return (it != stateOnField.end()) ? it->second : 0;
        };


        for (int y=0;y<10;y++){
            for (int x=0;x<10;x++){
                if (get(x, y) == HIT and get(x - 1, y) != HIT and get(x, y - 1) != HIT) {

                    int len = 1;
                    char direction = 'h';

                    // ищем окончание HIT и направление
                    if (get(x + 1, y) == HIT) {
                        direction = 'h';
                        while (get(x + len, y) == HIT) len++;
                    } else if (get(x, y + 1) == HIT) {
                        direction = 'v';
                        while (get(x, y + len) == HIT) len++;
                    }
                    
                    if (len==1){
                        if (get(x-1,y) == MISS and get(x+1,y) == MISS and get(x,y-1) == MISS and get(x,y+1) == MISS){
                            sunkShips[1]++;
                        }
                    }else{
                        int endX = (direction == 'h') ? x + len : x;
                        int endY = (direction == 'v') ? y + len : y;

                        int startX = (direction == 'h') ? x-1 : x;
                        int startY = (direction == 'v') ? y-1 : y;

                        if (get(startX,startY) == MISS and get(endX,endY) == MISS){
                            sunkShips[len]++;
                        }
                    }
                    
                }

            }
        }

        return sunkShips;
    };

    // сколько пустых клеток по направлению
    int getNullCell(int x, int y, std::string direct, const std::map<std::string, int> &stateOnField){
        auto get = [&](int x, int y) {
            if (x < 0 || x >= 10 || y < 0 || y >= 10) return MISS;
            std::string key =  std::format("{}_{}",x,y);
            auto it = stateOnField.find(key);
            return (it != stateOnField.end()) ? it->second : 0;
        };

        int count = 1;

        if (direct == "up"){
            while (get(x,y-count) == 0) count++;
        }
        if (direct == "down"){
            while (get(x,y+count) == 0) count++;
        }
        if (direct == "left"){
            while (get(x-count,y) == 0) count++;
        }
        if (direct == "right"){
            while (get(x+count,y) == 0) count++;
        }


        return count-1;
    }

};
