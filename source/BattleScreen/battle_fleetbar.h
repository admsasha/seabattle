#pragma once

#include <memory>
#include <unordered_map>

#include "engine/Widget.h"
#include "engine/widgets/WImage.h"


class BattleFleetBar : public Widget {
    private:
        std::unordered_map<int,std::shared_ptr<WImage>> ships;

    public:
        BattleFleetBar(Engine& engine, float x, float y);
        void clear();

        void setSunk(int index);
};