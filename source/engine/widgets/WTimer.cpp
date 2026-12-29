#include "WTimer.h"

WTimer::WTimer(Engine &engine): Widget{engine,0,0,0,0} {

}

void WTimer::onUpdate(float deltaTime){
    if (!is_run) return;

    passed_msec+=deltaTime;

    if (passed_msec>=set_msec){
        passed_msec-=set_msec;
        if (func_timeout) func_timeout();
    }
}

void WTimer::setTimer(float msec, std::function<void()> func){
    set_msec = msec;
    this->func_timeout = func;
}

void WTimer::start(){
    passed_msec = 0;
    is_run = true;
}

void WTimer::stop(){
    is_run = false;
}
