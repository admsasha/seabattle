#pragma once

#include <memory>
#include <vector>

#include "engine/Screen.h"
#include "engine/widgets/WImage.h"
#include "engine/widgets/WText.h"

#include "confirm_leave.h"
#include "board_panel.h"
#include "fleet_info.h"
#include "placement_ship.h"
#include "sound_effect.h"

class PlacementShipScreen : public Screen {
    private:
        std::vector<std::shared_ptr<PlacementShip>> listShips;
        float mouseStartX, mouseStartY;
        PlacementShip *selectShip = nullptr;

        std::shared_ptr<BoardPanel> board_panel;
        std::map<int,std::shared_ptr<FleetInfo>> fleet_row;

        std::shared_ptr<SoundEffect> soundEffect;

        std::shared_ptr<WText> placed_count;

        std::shared_ptr<WImage> btn_battle;
        std::shared_ptr<WText> btn_battle_label;

        bool isCanGoInBattle  = false;      // можно идти в бой (все корабли раставлены)

        void onMouseMotion(const SDL_Event &event) override;
        void onMouseButtonUp(const SDL_Event &event) override;
        void onEnter(const ScreenParams &params) override;

        std::shared_ptr<ConfirmLeave> confirmLeave;

        // Создание флота для переноса
        void initFleet();
        // Создание коробля
        void createShip(int id, int ndecks);

        // Очистить растановку флота
        void clearPlacementFleet();

        // Раставить случайным образом
        void randomPlacementFleet();

        void recalcFleetInfo();

        void goBattle();

    public:
        PlacementShipScreen(Engine& engine);
        void init();
};