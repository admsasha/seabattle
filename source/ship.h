#pragma once

#include <string>
#include <format>
#include <ranges>
#include <vector>
#include <string_view>
#include <algorithm>

#include <SDL3/SDL_rect.h>

struct Ship {
    int id;             // id
    int x;              // x
    int y;              // y
    int ndecks;         // количество палуб
    char direction = 'h';   // h - горизонтально, v - вертикально

    int hit=0;        // количество попаданий

    std::string to_string(){
        return std::format("{}_{}_{}_{}_{}",id,x,y,ndecks,direction);
    };

    void from_string(std::string_view data){
        std::vector<std::string> result;
        for (auto&& part : data | std::views::split('_')) {
            result.emplace_back(part.begin(), part.end());
        }
        id = std::stoi(result.at(0));
        x = std::stoi(result.at(1));
        y = std::stoi(result.at(2));
        ndecks = std::stoi(result.at(3));
        direction = result.at(4)[0];
    };

    // занимает ли корабль x/y
    bool isValidPoint(int x, int y){
        if (direction == 'h'){
            if (this->y==y and x>=this->x and x<=this->x+(ndecks-1)){
                return true;
            }
        }
        if (direction == 'v'){
            if (this->x==x and y>=this->y and y<=this->y+(ndecks-1)){
                return true;
            }
        }

        return false;
    }

    // получить занятые координаты
    std::vector<SDL_Point> getUsePoints(){
        std::vector<SDL_Point> points;
        if (direction=='h'){
            for (int i=0;i<ndecks;i++){
                points.push_back({x+i,y});
            }
        }
        if (direction=='v'){
            for (int i=0;i<ndecks;i++){
                points.push_back({x,y+i});
            }
        }


        return points;
    }

    // получить координаты ауры (точек вокруг него)
    std::vector<SDL_Point> getAuraPoints(){
        std::vector<SDL_Point> points;

        if (direction=='h'){
            points.push_back({x-1,y-1});
            points.push_back({x-1,y});
            points.push_back({x-1,y+1});

            for (int i=0;i<ndecks;i++){
                points.push_back({x+i,y-1});
                points.push_back({x+i,y+1});
            }

            points.push_back({x+ndecks,y-1});
            points.push_back({x+ndecks,y});
            points.push_back({x+ndecks,y+1});
        }
        if (direction=='v'){
            points.push_back({x-1,y-1});
            points.push_back({x,y-1});
            points.push_back({x+1,y-1});

            for (int i=0;i<ndecks;i++){
                points.push_back({x-1,y+i});
                points.push_back({x+1,y+i});
            }

            points.push_back({x-1,y+ndecks});
            points.push_back({x,y+ndecks});
            points.push_back({x+1,y+ndecks});
        }

        // удалить лишнии точки
        std::erase_if(points,[](const SDL_Point &point){
            return (point.x<0 or point.y<0 or point.x>=10 or point.y>=10);
        });

        return points;
    }
};