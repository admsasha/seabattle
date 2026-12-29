#include "Widget.h"

#include <algorithm> 
#include <ranges>
#include <functional>

#include "Engine.h"


Widget::Widget(Engine &engine, float x, float y, float w, float h) : engine(engine), x(x), y(y), width(w), height(h){
}

Widget::~Widget(){
    //SDL_Log("=> ~Widget");
}

bool Widget::isPendingDelete(){
    return pendingDelete;
}

void Widget::remove(){
    pendingDelete = true;
    for (auto& child : children) child->remove();    
}

void Widget::updateCleanup(){
    for (auto& child : children) {
        if (child->isPendingDelete()) {
            child->updateCleanup();
        }
    }

    children.erase(
        std::remove_if(children.begin(), children.end(), [](const std::shared_ptr<Widget>& child) {
            return child->isPendingDelete();
        }), 
        children.end()
    );
}

void Widget::setTexture(const std::string &textureName){
    if(textureName.empty()) return;
    texture = engine.getAssets().getTexture(textureName);
}

void Widget::setTexture(SDL_Texture *texture){
    this->texture = texture;
}

SDL_Texture *Widget::getTexture(){
    return texture;
}

void Widget::setTextureAlphaMod(float alpha){
    if (texture == nullptr) return;
    SDL_SetTextureAlphaModFloat(texture, alpha);
    SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_BLEND);
}

void Widget::getAbsolutePosition(float &outX, float &outY) const {
    outX += x;
    outY += y;
    if (parent){
        parent->getAbsolutePosition(outX,outY);
    }
}

SDL_FRect Widget::getAbsoluteScalePosition() const {
    float abs_x = 0;
    float abs_y = 0;
    getAbsolutePosition(abs_x,abs_y);

    float deltaX = (engine.getWindowSize().w - engine.getTemplateWindowSize().w*engine.scale())/2;
    float deltaY = (engine.getWindowSize().h - engine.getTemplateWindowSize().h*engine.scale())/2;
    return SDL_FRect {(deltaX+abs_x)*engine.scale(),(deltaY+abs_y)*engine.scale(),width*engine.scale(),height*engine.scale()};
}

void Widget::show(){
    this->visible = true;
}

void Widget::hide(){
    this->visible = false;
}

// Установка глубины
void Widget::setZ(uint value){
    this->z = value;
}

// получить Children отсортированных по Z
std::vector<std::shared_ptr<Widget>> Widget::getChildrenOrderZ(){
    std::vector<std::shared_ptr<Widget>> result = children;
    std::ranges::sort(result, std::less{}, &Widget::getZ);

    return result;
}

void Widget::setSize(float w, float h){
    this->width = w;
    this->height = h;
}

void Widget::move(float x, float y)
{
    this->x = x;
    this->y = y;
}

void Widget::setUserData(const std::string &key, const std::string &value){
    this->userData[key] = value;
}

std::string Widget::getUserData(const std::string &key, const std::string &default_value){
    auto it = userData.find(key);
    if (it != userData.end()){
        return it->second;
    }

    return default_value;
}

void Widget::setActionHandler(bool value){
    this->actionHandler = value;
}

SDL_FRect Widget::getRect(){
    return SDL_FRect(x,y,width,height);
}

bool Widget::handleEvent(const SDL_Event &event){
    if (!this->visible or this->isPendingDelete()) return false;

    auto childrens = getChildrenOrderZ();
    for (auto it = childrens.rbegin(); it != childrens.rend(); ++it) {
        if ((*it)->handleEvent(event)) return true;
    }

    // если убрана обработка
    if (!this->actionHandler) return false;


    SDL_FRect rect_windows = engine.getWindowSize();

    switch (event.type) {
        case SDL_EVENT_QUIT: {
            //return false;
            break;
        }
        case SDL_EVENT_WINDOW_RESIZED: {
            //onWindowResized(event);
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

            SDL_FRect scaleRect = getAbsoluteScalePosition();

            if (logicalX>=scaleRect.x and logicalX<=scaleRect.x+scaleRect.w and
                logicalY>=scaleRect.y and logicalY<=scaleRect.y+scaleRect.h)
            {
                if (!isHovered){
                    onMouseEnter(event);
                    isHovered = true;
                }
            } else {
                if (isHovered){
                    onMouseLeave(event);
                    isHovered = false;
                }
            }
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

            SDL_FRect scaleRect = getAbsoluteScalePosition();

            if (logicalX>=scaleRect.x and logicalX<=scaleRect.x+scaleRect.w and
                logicalY>=scaleRect.y and logicalY<=scaleRect.y+scaleRect.h)
            {
                //SDL_Log("Widget: SDL_EVENT_FINGER_DOWN %.2fx%.2f scale: %.2f",logicalX,logicalY,engine.scale());
                onMouseButtonDown(event);
                doAction(EngineTypes::EVENT_TYPE::EVENT_FINGER_DOWN,event);
                mouseClickTime = SDL_GetTicks();
                return true;
            }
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

            SDL_FRect scaleRect = getAbsoluteScalePosition();

            if (logicalX>=scaleRect.x and logicalX<=scaleRect.x+scaleRect.w and
                logicalY>=scaleRect.y and logicalY<=scaleRect.y+scaleRect.h)
            {
                //SDL_Log("Widget SDL_EVENT_FINGER_UP %.2fx%.2f",logicalX,logicalY);
                onMouseButtonUp(event);
                doAction(EngineTypes::EVENT_TYPE::EVENT_FINGER_UP,event);

                // onClick
                if (mouseClickTime>0){
                    if (SDL_GetTicks()-mouseClickTime < doubleClickDelay){
                        onMouseClick(event);
                        doAction(EngineTypes::EVENT_TYPE::EVENT_ON_CLICK,event);
                    }
                }
            }
                
            mouseClickTime = 0;
            break;
        }

    }

    return false;
}

void Widget::update(float deltaTime) {
    if (isPendingDelete()) return;

    onUpdate(deltaTime);

    auto childrens = getChildrenOrderZ();
    for (auto& child : childrens) {
        child->update(deltaTime);
    }
}

void Widget::render() {
    if (!this->visible or isPendingDelete()) return;
    
    SDL_Texture *texture = getTexture();
    if (texture!=nullptr){
        SDL_FRect dest{getAbsoluteScalePosition()};
        SDL_RenderTexture(engine.getRenderer(), texture, NULL, &dest);
    }   

    auto childrens = getChildrenOrderZ();
    for (auto& child : childrens) {
        child->render();
    }
}

Engine& Widget::getEngine(){
    return engine;
}

void Widget::addEventListener(EngineTypes::EVENT_TYPE type, std::function<void(const SDL_Event &event)> func){
    callbackActions[type] = func;
}

// Перестроить порядок. widget в самый вверх
void Widget::raiseChildren(Widget *widget){
    uint max=0;
    uint widget_z=widget->getZ();
    for (auto& child : children) {
        if (child.get()==widget) continue;

        if (widget_z>0){
            uint child_z = child->getZ();
            if (child_z>widget_z and child_z>0){
                child->setZ(child_z-1);
            }
        }
        max = std::max(max,child->getZ());
    }

    widget->setZ(max+1);
}

// Поднять widget поверх всех
void Widget::raise(){
    if (parent){
        parent->raiseChildren(this);
    }
}

// выполнить callback на событие
void Widget::doAction(EngineTypes::EVENT_TYPE type, const SDL_Event &event){
    auto it = callbackActions.find(type);
    if (it != callbackActions.end()) {
        it->second(event);
    }
}
