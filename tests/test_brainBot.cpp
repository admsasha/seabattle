#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <SDL3/SDL.h>

#include "BattleScreen/brain_bot.h"

TEST(TestBrainBot, Test1) {
    BrainBot brainBot;

    std::map<std::string, int> stateOnField = {
        {"0_0",2},
        {"1_0",1}
    };

    SDL_Point p = brainBot.nextTurn(stateOnField);
    EXPECT_TRUE (p.x == 0 and p.y == 1) << "point x=" << p.x << ", y=" << p.y;
}

TEST(TestBrainBot, TestDoubleHit) {
    BrainBot brainBot;

    std::map<std::string, int> stateOnField = {
        {"5_5",2},
        {"5_4",2},
        {"5_3",1}
    };

    SDL_Point p = brainBot.nextTurn(stateOnField);
    EXPECT_TRUE (p.x == 5 and p.y == 6) << "point x=" << p.x << ", y=" << p.y;
}


// вертикальный корабль
TEST(TestBrainBot, TestSunkShipVertical){
    BrainBot brainBot;

    std::map<std::string, int> stateOnField = {
        {"5_3",1},
        {"5_4",2},
        {"5_5",2},
        {"5_6",1},
    };

    std::map<int,int> result = brainBot.getSunkShip(stateOnField);
    EXPECT_TRUE (result[2]==1) << "result[2]="<<result[2];
}

// горизонтальный корабль
TEST(TestBrainBot, TestSunkShipHorizontal){
    BrainBot brainBot;

    std::map<std::string, int> stateOnField = {
        {"3_3",1},
        {"4_3",2},
        {"5_3",2},
        {"6_3",1},
    };

    std::map<int,int> result = brainBot.getSunkShip(stateOnField);
    EXPECT_TRUE (result[2]==1) << "result[2]="<<result[2];
}

// 1-палубный корабль
TEST(TestBrainBot, TestSunkShipOne){
    BrainBot brainBot;

    std::map<std::string, int> stateOnField = {
        {"3_3",1},
        {"4_3",2},
        {"5_3",1},
        {"4_2",1},
        {"4_4",1},
    };

    std::map<int,int> result = brainBot.getSunkShip(stateOnField);
    EXPECT_TRUE (result[1]==1) << "result[1]="<<result[1];
}

// незавершенный горизонтальный корабль
TEST(TestBrainBot, TestSunkShipUnfinishedHorizontal){
    BrainBot brainBot;

    std::map<std::string, int> stateOnField = {
        {"3_3",1},
        {"4_3",2},
        {"5_3",2},
    };

    std::map<int,int> result = brainBot.getSunkShip(stateOnField);
    EXPECT_TRUE (result[2]==0) << "result[2]="<<result[2];



    std::map<std::string, int> stateOnField2 = {
        {"4_3",2},
        {"5_3",2},
        {"5_3",1},
    };

    std::map<int,int> result2 = brainBot.getSunkShip(stateOnField2);
    EXPECT_TRUE (result2[2]==0) << "result2[2]="<<result2[2];
}

// незавершенный 1-палубный корабль
TEST(TestBrainBot, TestSunkShipUnfinishedOne){
    BrainBot brainBot;

    std::map<std::string, int> stateOnField = {
        {"3_3",1},
        {"4_3",2},
        {"5_3",1},
        {"4_2",1},
    };

    std::map<int,int> result = brainBot.getSunkShip(stateOnField);
    EXPECT_TRUE (result[1]==0) << "result[1]="<<result[1];
}

// Проверка подсчета длины 
TEST(TestBrainBot, TestNullCell){
    BrainBot brainBot;

    std::map<std::string, int> stateOnField = {
        {"3_3",1},
        {"7_3",1},
    };

    int count = brainBot.getNullCell(4,3,"right",stateOnField);
    EXPECT_EQ(count,2);

    int count2 = brainBot.getNullCell(7,3,"right",stateOnField);
    EXPECT_EQ(count2,2);

    int count3 = brainBot.getNullCell(0,3,"right",stateOnField);
    EXPECT_EQ(count3,2);
}