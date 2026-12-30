#include "Engine.h"

#include <cmath>
#include <algorithm> 

#include "SDL3_image/SDL_image.h"
#include "SDL3_ttf/SDL_ttf.h"
#include "SDL3_mixer/SDL_mixer.h"

#include "Screen.h"


bool Engine::init(const std::string& title, int width, int height) {
    //SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight");
    SDL_SetHint(SDL_HINT_RENDER_VSYNC, "1");

    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)){
        SDL_Log("SDL_Init Error: %s", SDL_GetError());
        return false;
    }

    const char* platformName = SDL_GetPlatform();

    template_width = width;
    template_height = height;


    if (!TTF_Init()) {
        SDL_LogError(SDL_LOG_CATEGORY_CUSTOM, "Error %s", SDL_GetError());
        return false;
    }

    if (!MIX_Init()) {
        SDL_LogError(SDL_LOG_CATEGORY_CUSTOM, "MIX_Init failed: %s", SDL_GetError());
        return false;
    }
    
    // create a window
    if (strcmp(platformName, "Android") == 0) {
        window = SDL_CreateWindow(title.c_str(), template_width, template_height,  SDL_WINDOW_FULLSCREEN | SDL_WINDOW_RESIZABLE);
    }else{
        window = SDL_CreateWindow(title.c_str(), template_width, template_height,  SDL_WINDOW_RESIZABLE);
    }
    if (!window){
        SDL_LogError(SDL_LOG_CATEGORY_CUSTOM, "Error %s", SDL_GetError());
        return false;
    }


    renderer = SDL_CreateRenderer(window, nullptr);
    if (!renderer) {
        SDL_LogError(SDL_LOG_CATEGORY_CUSTOM, "Error %s", SDL_GetError());
        return false;
    }    

    assetManager.init(renderer);
    mixerManager.init();

    return true;
}

Engine::~Engine() {
    screenFactory.clear();
    assetManager.cleanup();
    mixerManager.stop();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_Quit();
    MIX_Quit();
    SDL_Quit();
}

float Engine::scale() {
    int physicalWidth, physicalHeight;
    SDL_GetWindowSize(window, &physicalWidth, &physicalHeight);
    
    float scaleX =  static_cast<float>(physicalWidth) / template_width;
    float scaleY = static_cast<float>(physicalHeight) / template_height;

    return fmin(scaleX, scaleY);
}

// получить размер физического окна
SDL_FRect Engine::getWindowSize() {
    int physicalWidth, physicalHeight;
    SDL_GetWindowSize(window, &physicalWidth, &physicalHeight);
    
    return SDL_FRect{0.0f,0.0f,static_cast<float>(physicalWidth), static_cast<float>(physicalHeight)};
}   
    
// получить размер шаблоного окна
SDL_FRect Engine::getTemplateWindowSize() {
    return SDL_FRect{0,0,template_width,template_height};
}

void Engine::setWindowIcon(const std::string &filename){
    SDL_Surface *icon = IMG_Load((AssetManager::pathAssets()+"/"+filename).c_str());
    if (icon) {
        SDL_SetWindowIcon(window, icon);
        SDL_DestroySurface(icon);
    }
}

void Engine::changeScreen(const std::string& name, const ScreenParams &params) {
    if (screenFactory.find(name) == screenFactory.end()) {
        SDL_Log("Screen not registered: %s", name.c_str());
        return;
    }
    nextScreenName = name;
    nextParams = params;
}


// Получение координат мыши из Event, нормализуя в координаты экрана
// Учитывается scale и смещение
SDL_FPoint Engine::getMousePointFromEvent(const SDL_Event &event){
    SDL_FRect rect_windows = getWindowSize();

    std::vector<SDL_EventType> mouseEvents = {
        SDL_EVENT_MOUSE_BUTTON_UP,
        SDL_EVENT_MOUSE_BUTTON_DOWN,
        SDL_EVENT_MOUSE_MOTION,
        SDL_EVENT_MOUSE_WHEEL,
        SDL_EVENT_MOUSE_ADDED,
        SDL_EVENT_MOUSE_REMOVED
    };

    float logicalX = event.tfinger.x * rect_windows.w;
    float logicalY = event.tfinger.y * rect_windows.h;

    if (std::find(mouseEvents.begin(), mouseEvents.end(), event.type) != mouseEvents.end()){
        logicalX = event.button.x;
        logicalY = event.button.y;
    }

    float deltaX = (rect_windows.w - getTemplateWindowSize().w*scale())/2;
    float deltaY = (rect_windows.h - getTemplateWindowSize().h*scale())/2;

    return SDL_FPoint(logicalX-deltaX,logicalY-deltaY);
}

void Engine::updateScreenTransition() {
    if (!nextScreenName.empty()) {
        if (currentScreen) currentScreen->onExit();
        currentScreen = screenFactory[nextScreenName];
        currentScreen->onEnter(nextParams);
        nextScreenName = "";
    }
}

void Engine::run() {
    Uint64 lastTime = SDL_GetTicks();

    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
            if (currentScreen) currentScreen->handleEvent(event);
        }

        Uint64 currentTime = SDL_GetTicks();
        float deltaTime = (currentTime - lastTime);
        lastTime = currentTime;

        updateScreenTransition();
        if (currentScreen) currentScreen->update(deltaTime);

        
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        if (currentScreen) currentScreen->render();

        SDL_RenderPresent(renderer);
    }
}
