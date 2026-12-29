#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <vector>

#include <SDL3/SDL.h>

#include "engine/CustomParams.h"

TEST(TestCustomParams, ParamString) {
    CustomParams params;
    params.set("test1",std::string("string"));

    EXPECT_TRUE(params.get<std::string>("test1") == "string");

}

TEST(TestCustomParams, ParamChar) {
    CustomParams params;
    params.set("test","str");

    EXPECT_TRUE(params.get<const char*>("test") == "str");
}

TEST(TestCustomParams, ParamSDL_Point) {
    CustomParams params;
    params.set("test2",SDL_Point(1,2));

    SDL_Point p = params.get<SDL_Point>("test2");
    EXPECT_TRUE(p.x==1 and p.y==2);
}

TEST(TestCustomParams, ParamVector) {
    CustomParams params;
    params.set("test",std::vector<int>{1,2,3,4});

    std::vector<int> v = params.get<std::vector<int>>("test");
    EXPECT_TRUE(v.size()==4);
    EXPECT_TRUE(v[0]==1);
    EXPECT_TRUE(v[1]==2);
    EXPECT_TRUE(v[2]==3);
    EXPECT_TRUE(v[3]==4);
}