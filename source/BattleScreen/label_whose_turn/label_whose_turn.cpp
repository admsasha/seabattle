#include "label_whose_turn.h"

LabelWhoseTurn::LabelWhoseTurn(Engine &engine, float x, float y) : Widget (engine,x,y, 300, 63){
    setTexture("images/buttons/btn_primary_300x58_default.png");

    label = createChild<WText>(0, 0);
}

void LabelWhoseTurn::setWhoseTurn(std::string_view whose){
    if (whose == "me"){
        setTexture("images/buttons/btn_primary_300x58_default.png");
        label->setText(tr("Your turn"),"fonts/Rubik-Black.ttf",28,{0x4A,0x26,0x00});
    }else{
        setTexture("images/buttons/btn_danger_300x58_default.png");
        label->setText(tr("Enemy's turn"),"fonts/Rubik-Black.ttf",28,{0xFF,0xFF,0xFF});
    }

    label->moveToCenter(0, 0, 300, 58);
}
