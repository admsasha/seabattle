#include "engine/Engine.h"
#include "Loader/LoaderScreen.h"

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3/SDL_main.h>

int main(int argc, char* argv[]) {
    Engine engine;

    SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight");

    // Инициализируем движок
    if (!engine.init("Sea Battle!", 1280, 720)) {
        return -1;
    }

    engine.setWindowIcon("images/icons/icon_anchor_1E63C4_76.png");

    engine.registerScreen<LoaderScreen>("loader");

    engine.changeScreen("loader");
    engine.run();

    return 0;
}