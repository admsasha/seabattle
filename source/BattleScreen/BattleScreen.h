#pragma once

#include <memory>

#include <SDL3/SDL_stdinc.h>

#include "engine/Screen.h"
#include "engine/widgets/WImage.h"
#include "engine/widgets/WText.h"
#include "engine/widgets/WTimer.h"

#include "pause_modal.h"
#include "battle_panel.h"
#include "battle_fleetbar.h"
#include "sound_effect.h"
#include "label_whose_turn/label_whose_turn.h"
#include "confirm_restart_modal/confirm_restart_modal.h"
#include "confirm_surrender_modal/confirm_surrender_modal.h"
#include "brain_bot.h"


class BattleScreen : public Screen {
    private:
        std::vector<Ship> myFleet;
        std::vector<Ship> enemyFleet;

        std::shared_ptr<PauseModal> pauseModal;
        std::shared_ptr<ConfirmRestartModal> confirmRestartModal;
        //std::shared_ptr<ConfirmSurrenderModal> confirmSurrenderModal;

        std::shared_ptr<BattlePanel> me_panel;
        std::shared_ptr<BattlePanel> enemy_panel;

        std::shared_ptr<BattleFleetBar> me_fleetbar;
        std::shared_ptr<BattleFleetBar> enemy_fleetbar;

        std::shared_ptr<WTimer> timer1;

        std::shared_ptr<LabelWhoseTurn> labelWhoseTurn;
        std::shared_ptr<WImage> turn_arrow;

        std::map<std::string,int> me_turns;
        std::map<std::string,int> enemy_turns;

        BrainBot brainBot;

        std::shared_ptr<SoundEffect> soundEffect;

        // чей ход
        bool walking = true;
        void setWalking(bool value);

        // счетчики
        int count_turn = 0;
        Uint64 start_time = 0;

        // расстановка кораблей и придумывание расстановки флота у соперника
        void reloadGame();

        void initMyFleet(const ScreenParams &params);

        void turn(const SDL_Event& event);
        void turn_enemy();

        // Проверить, подтоплен ли флот
        bool isEndGame(const std::vector<Ship> &fleet);

        // перейти в окно ResultBattleScreen
        void showEndGame(std::string_view type);


    public:
        explicit BattleScreen(Engine& engine);
        void init();

        void onEnter(const ScreenParams &params) override;

};