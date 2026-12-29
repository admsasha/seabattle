#include "Screen.h"


Screen::Screen(Engine &engine) : engine(engine) {
    rootWidget = std::make_shared<Widget>(engine, 0, 0, engine.getTemplateWidth(), engine.getTemplateHeight());
}

void Screen::removeChild(const std::shared_ptr<Widget> &child){

}

void Screen::setBackground(const std::string &filename){
    rootWidget->setTexture(filename);
}

void Screen::handleEvent(const SDL_Event &event){
    SDL_FRect rect_windows = engine.getWindowSize();

    switch (event.type) {
        case SDL_EVENT_QUIT: {
            //return false;
            break;
        }
        case SDL_EVENT_WINDOW_RESIZED: {
            onWindowResized(event);
            break;
        }
        // движение мышкой
        case SDL_EVENT_FINGER_MOTION:
        case SDL_EVENT_MOUSE_MOTION: {
            float logicalX = event.tfinger.x * rect_windows.w;
            float logicalY = event.tfinger.y * rect_windows.h;
            if (event.type == SDL_EVENT_MOUSE_MOTION){
                logicalX = event.button.x;
                logicalY = event.button.y;
            }

            onMouseMotion(event);
            break;
        }

        case SDL_EVENT_MOUSE_BUTTON_DOWN:
        case SDL_EVENT_FINGER_DOWN: {
            float logicalX = event.tfinger.x * rect_windows.w;
            float logicalY = event.tfinger.y * rect_windows.h;
            if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN){
                logicalX = event.button.x;
                logicalY = event.button.y;
            }
            
            onMouseButtonDown(event);
            break;
        }

        case SDL_EVENT_MOUSE_BUTTON_UP:
        case SDL_EVENT_FINGER_UP: {
            float logicalX = event.tfinger.x * (float)rect_windows.w;
            float logicalY = event.tfinger.y * (float)rect_windows.h;
            if (event.type == SDL_EVENT_MOUSE_BUTTON_UP){
                logicalX = event.button.x;
                logicalY = event.button.y;
            }

            onMouseButtonUp(event);
            break;
        }
    }

    rootWidget->handleEvent(event);
}

void Screen::update(float deltaTime){
    onUpdate(deltaTime);
    rootWidget->update(deltaTime);
    rootWidget->updateCleanup();
}

void Screen::render(){
    rootWidget->render();
}
