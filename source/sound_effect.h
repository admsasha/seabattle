#pragma once

#include <memory>
#include <format>

#include "engine/Engine.h"

#include "IniConfig.h"

class SoundEffect {
    private:
        Engine &engine;
        std::shared_ptr<IniConfig> config;

    public:
        SoundEffect(Engine &engine): engine(engine) {
            char* prefPath = SDL_GetPrefPath("dansoft", "seabattle");
            std::string filename = std::format("{}/config.ini",prefPath);
            config = std::make_shared<IniConfig>(filename);
        };

        // клики
        void playClick(){
            if (config->getValueInt("settings","sound",1)){
                engine.getMixer().playMusic("sounds/ui_click.ogg");
            }
        };

        // промазал
        void playMiss(){
            if (config->getValueInt("settings","sound",1)){
                engine.getMixer().playMusic("sounds/miss.ogg");
            }
        };

        // попал в корабль
        void playHit(){
            if (config->getValueInt("settings","sound",1)){
                engine.getMixer().playMusic("sounds/hit.ogg");
            }
        };
        
        // выстрел
        void playShot(){
            if (config->getValueInt("settings","sound",1)){
                engine.getMixer().playMusic("sounds/shot.ogg");
            }
        };

        // корабль потоплен
        void playSunk(){
            if (config->getValueInt("settings","sound",1)){
                engine.getMixer().playMusic("sounds/sunk.ogg");
            }
        };

        void playToggle(){
            if (config->getValueInt("settings","sound",1)){
                engine.getMixer().playMusic("sounds/ui_toggle.ogg");
            }
        };

        void playTurn(){
            if (config->getValueInt("settings","sound",1)){
                engine.getMixer().playMusic("sounds/turn.ogg");
            }
        };

        // возврат или закрытие окна
        void playBack(){
            if (config->getValueInt("settings","sound",1)){
                engine.getMixer().playMusic("sounds/ui_back.ogg");
            }
        };
        
        // начало боя
        void playBattleStart(){
            if (config->getValueInt("settings","sound",1)){
                engine.getMixer().playMusic("sounds/battle_start.ogg");
            }
        };

        // победа
        void playVictory(){
            if (config->getValueInt("settings","sound",1)){
                engine.getMixer().playMusic("sounds/victory.ogg");
            }
        };

        // поражение
        void playDefeat(){
            if (config->getValueInt("settings","sound",1)){
                engine.getMixer().playMusic("sounds/defeat.ogg");
            }
        };

     
        // корабль взят для перемещения
        void playShipPickup(){
            if (config->getValueInt("settings","sound",1)){
                engine.getMixer().playMusic("sounds/ship_pickup.ogg");
            }
        };

        // корабль успешно установлен
        void playShipPlace(){
            if (config->getValueInt("settings","sound",1)){
                engine.getMixer().playMusic("sounds/ship_place.ogg");
            }
        };
        
};