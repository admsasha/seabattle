#include "WImage.h"

WImage::WImage(Engine& engine, float x, float y, float w, float h, const std::string &textureName) : Widget{engine,x,y,w,h} {
    if (!textureName.empty()){
        setTexture(textureName);
    }
}