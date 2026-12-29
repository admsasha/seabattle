#pragma once

#include <string_view>

#include "engine/Screen.h"
#include "engine/widgets/WImage.h"
#include "engine/widgets/WText.h"

class ResultBattleScreen : public Screen {
    private:
        std::shared_ptr<WText> subtitle;
        std::shared_ptr<WImage> logo;
        std::shared_ptr<WImage> ribbon;

        std::shared_ptr<WText> stat1_value;
        std::shared_ptr<WText> stat2_value;
        std::shared_ptr<WText> stat3_value;


    public:
        ResultBattleScreen(Engine& engine);
        void init();

        void onEnter(const ScreenParams &params) override;

        void setResult(std::string_view result);
};