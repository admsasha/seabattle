#pragma once

#include <memory>
#include <list>
#include <vector>
#include <string_view>

#include "engine/Screen.h"
#include "engine/Widget.h"
#include "engine/widgets/WImage.h"
#include "engine/widgets/WText.h"

#include "ship.h"

class BattlePanel : public Widget {
    private:
        std::shared_ptr<WImage> board;
        std::list<std::shared_ptr<Widget>> listObjecs;
        std::vector<Ship> fleet;

        std::string panelType;
        int sizeCell;       // размер ячейки

        std::function<void(const SDL_Event& event)> funcOnClick;

    public:
        BattlePanel(Engine& engine, float x, float y, std::string type, const std::string &title);
        void clear();

        SDL_Point getPoint(float point_x, float point_y);
        void setMark(std::string_view mark, int x, int y);
        void setDamagedShip(Ship ship);

        void setFleet(std::vector<Ship> fleet);

        void onClick(std::function<void(const SDL_Event& event)> func);
};