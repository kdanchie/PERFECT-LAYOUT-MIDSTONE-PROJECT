#include "LevelConfig.h"

LevelConfig GetLevel1Config(){
    LevelConfig level1 = {
        "assets/maps/testmap.tmx",
        "assets/maps/tileset.png",
        5, 3,   //  Room Starting Point(col, row)
        15, 8,  //  Grid Size(cols, rows)
        {
            //                      (position) (funniture size)
            // { Element, Category, col, row, spanCols, spanRows }
            { "Irys", FengShuiElement::Wood,  Category::Plant,    1, 1, 1, 1},
            { "Lamp", FengShuiElement::Fire,  Category::Electric, 4, 2, 2, 1},
            { "Bed", FengShuiElement::Water, Category::Rest,     8, 1, 2, 2},
            { "Closet", FengShuiElement::Earth, Category::Storage,  12, 4, 1, 2},
            { "TV", FengShuiElement::Metal, Category::Electric, 2, 5, 1, 1},
            { "Sofa",  FengShuiElement::Fire,  Category::Rest,     1, 3, 2, 1 }, // for inventory scrolling test
            { "Desk",  FengShuiElement::Wood,  Category::Storage, 10, 5, 1, 1 }, 
            { "Chair", FengShuiElement::Metal, Category::Rest,     5, 5, 1, 1 }, 
        },
        {
            { 6, 7, CellType::Door },
            { 7, 7, CellType::Door },
            { 8, 7, CellType::Door }
        },
        level1.targetScore = 1000
    };

    return level1;
}

LevelConfig GetLevel2Config() {
    LevelConfig level2 = {
        "assets/maps/testmap.tmx",
        "assets/maps/tileset.png",
        5, 3,   //  Room Starting Point(col, row)
        15, 8,  //  Grid Size(cols, rows)
        {

            { "Irys", FengShuiElement::Wood,  Category::Plant,    1, 1, 1, 1},
            { "Lamp", FengShuiElement::Fire,  Category::Electric, 4, 2, 2, 1},
            { "Bed", FengShuiElement::Water, Category::Rest,     8, 1, 2, 2},
            { "Closet", FengShuiElement::Earth, Category::Storage,  12, 4, 1, 2},
            { "TV", FengShuiElement::Metal, Category::Electric, 2, 5, 1, 1}
        },
        {
            { 6, 7, CellType::Door },
            { 7, 7, CellType::Door },
            { 8, 7, CellType::Door }
        }
    };

    return level2;
}