#include "board_panel.h"

BoardPanel::BoardPanel(Engine &engine, float x, float y) : Widget (engine,x,y,526,528){
    std::string lang = engine.getLanguageManager().getLanguage();

    setTexture("images/panels/panel_blue_526x520.png");

    board = createChild<WImage>(56, 50, 440, 440);
    board->setTexture("images/board/board_c44.png");

    std::string str{"ABCDEFGHIJ"};
    
    for (int i=0;i<10;i++){
        auto board_col_s = createChild<WText>(0, 0);
        board_col_s->setText(str.substr(i,1),"fonts/Rubik-ExtraBold.ttf",17,{0xFF,0xFF,0xFF});
        board_col_s->moveToCenter(56+i*44, 26, 44, 20);

        auto board_col_n = createChild<WText>(0, 0);
        board_col_n->setText(std::to_string(i+1),"fonts/Rubik-ExtraBold.ttf",16,{0xFF,0xFF,0xFF});
        board_col_n->moveToCenter(26, 50+i*44, 26, 44);
    }

}

// Получить клетку по позиции координат
SDL_Point BoardPanel::getPoint(float point_x, float point_y){
    float board_offset_x = board.get()->getRect().x;
    float board_offset_y = board.get()->getRect().y;
    float cell_size = 43;

    float rel_x = point_x - board_offset_x;
    float rel_y = point_y - board_offset_y;

    int col = rel_x / cell_size;
    int row = rel_y / cell_size;

    if (col < 0 || col >= 10 || row < 0 || row >= 10) {
        return SDL_Point{-1, -1};
    }

    return SDL_Point{col, row};
}

SDL_FPoint BoardPanel::getPositionPoint(int x, int y){
    float board_offset_x = board.get()->getRect().x;
    float board_offset_y = board.get()->getRect().y;
    float cell_size = 43;

    return SDL_FPoint(x*1+board_offset_x+x*cell_size,y*1+board_offset_y+y*cell_size);
}
