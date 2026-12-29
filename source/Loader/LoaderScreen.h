#pragma once

#include <memory>

#include "engine/Screen.h"
#include "engine/widgets/WImage.h"
#include "engine/widgets/WText.h"
#include "engine/tools/Profiler.h"

class LoaderScreen : public Screen {
    private:
        int process = 0;
        std::shared_ptr<WText> progress_text;
        std::shared_ptr<WImage> progress_fill;

        Profiler gPr;

    public:
        LoaderScreen(Engine& engine);
        void init();

        void onUpdate(float deltaTime) override;
};