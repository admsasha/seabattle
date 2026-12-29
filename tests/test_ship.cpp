#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <SDL3/SDL.h>

#include "ship.h"

TEST(TestShip, IsValidPoint1) {
    Ship ship{1,1,2,4,'h'};

    // валидные параметры
    EXPECT_TRUE(ship.isValidPoint(1,2));
    EXPECT_TRUE(ship.isValidPoint(2,2));
    EXPECT_TRUE(ship.isValidPoint(3,2));
    EXPECT_TRUE(ship.isValidPoint(4,2));

    // не валидные параметры
    EXPECT_FALSE(ship.isValidPoint(1,1));
    EXPECT_FALSE(ship.isValidPoint(0,0));
    EXPECT_FALSE(ship.isValidPoint(5,5));
    EXPECT_FALSE(ship.isValidPoint(1,5));
    EXPECT_FALSE(ship.isValidPoint(3,3));
}

TEST(TestShip, IsValidPoint2) {
    Ship ship{1,5,9,3,'h'};

    // валидные параметры
    EXPECT_TRUE(ship.isValidPoint(5,9));
    EXPECT_TRUE(ship.isValidPoint(6,9));
    EXPECT_TRUE(ship.isValidPoint(7,9));

    // не валидные параметры
    EXPECT_FALSE(ship.isValidPoint(8,9));
    EXPECT_FALSE(ship.isValidPoint(4,9));
    EXPECT_FALSE(ship.isValidPoint(5,8));
    EXPECT_FALSE(ship.isValidPoint(6,8));
    EXPECT_FALSE(ship.isValidPoint(7,8));
}


MATCHER_P(PointEq, expected, "") {
    return arg.x == expected.x and arg.y == expected.y;
}

using ::testing::ElementsAre;

TEST(TestShip, UsePoints) {
    Ship ship(1, 5, 3, 3, 'h');
    EXPECT_THAT(ship.getUsePoints(), ElementsAre(
        PointEq(SDL_Point{5, 3}),
        PointEq(SDL_Point{6, 3}),
        PointEq(SDL_Point{7, 3})
    ));

}

TEST(TestShip, AuraPoints) {
    Ship ship(1, 9, 9, 1, 'h');
    EXPECT_THAT(ship.getAuraPoints(), ElementsAre(
        PointEq(SDL_Point{8, 8}),
        PointEq(SDL_Point{8, 9}),
        PointEq(SDL_Point{9, 8})
    ));

}
