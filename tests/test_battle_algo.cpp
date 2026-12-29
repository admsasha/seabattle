#include <gtest/gtest.h>
#include <vector>

#include "ship.h"
#include "battle_algo.h"

// Тестовый класс-фикстура для настройки окружения
class BattleAlgoTest : public ::testing::Test {
protected:
    BattleAlgo algo;
    std::vector<Ship> existing_ships;
};

// Успешные тесты
TEST_F(BattleAlgoTest, ValidPlacementEmptyBoard) {
    // Горизонтальный корабль в углу (0,0)
    Ship h_ship{1, 0, 0, 3, 'h'};
    EXPECT_TRUE(algo.isValidPlace(existing_ships, h_ship));

    // Вертикальный корабль в другом углу (9,6) — занимает y от 6 до 9
    Ship v_ship{2, 9, 6, 4, 'v'};
    EXPECT_TRUE(algo.isValidPlace(existing_ships, v_ship));
}

// Тесты на выход за границы поля
TEST_F(BattleAlgoTest, OutOfBoundsNegativeCoordinates) {
    Ship bad_ship{1, -1, 5, 2, 'h'};
    EXPECT_FALSE(algo.isValidPlace(existing_ships, bad_ship));
}

TEST_F(BattleAlgoTest, OutOfBoundsRight) {
    // Начинается на 8, длина 3 -> займет 8, 9, 10 (выход за границу)
    Ship bad_ship{1, 8, 5, 3, 'h'};
    EXPECT_FALSE(algo.isValidPlace(existing_ships, bad_ship));
}

TEST_F(BattleAlgoTest, OutOfBoundsBottom) {
    // Начинается на 7, длина 4 -> займет 7, 8, 9, 10
    Ship bad_ship{1, 5, 7, 4, 'v'};
    EXPECT_FALSE(algo.isValidPlace(existing_ships, bad_ship));
}

// Тесты на пересечение и касание
TEST_F(BattleAlgoTest, CollisionAndProximityAlerts) {
    existing_ships.push_back(Ship{1, 2, 2, 3, 'h'});

    // Полное пересечение (попытка поставить туда же)
    Ship overlap_ship{2, 2, 2, 3, 'h'};
    EXPECT_FALSE(algo.isValidPlace(existing_ships, overlap_ship));

    // Касание «нос к носу»
    Ship touch_right{3, 5, 2, 2, 'h'};
    EXPECT_FALSE(algo.isValidPlace(existing_ships, touch_right));

    // Касание параллельно сверху
    Ship touch_top{4, 3, 1, 2, 'h'};
    EXPECT_FALSE(algo.isValidPlace(existing_ships, touch_top));

    // Касание по диагонали
    Ship touch_diagonal{5, 1, 1, 1, 'h'};
    EXPECT_FALSE(algo.isValidPlace(existing_ships, touch_diagonal));

    // Валидное размещение через одну клетку
    Ship valid_distance{6, 2, 4, 3, 'h'};
    EXPECT_TRUE(algo.isValidPlace(existing_ships, valid_distance));
}
