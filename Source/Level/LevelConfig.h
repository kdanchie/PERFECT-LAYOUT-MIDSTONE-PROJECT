#pragma once
#include <string>
#include <vector>
#include "FengShuiTypes.h"
#include "Furniture.h"
#include "Grid.h"

// Generation Settings for Individual Furniture Items
struct FurnitureSpawnData {
    std::string name = "Furniture";
    FengShuiElement element;
    Category category;
    int col, row;           // Initial Position
    int spanCols, spanRows; // Initial Width and Height
};

//Configuration of special tiles (For example: doors, windows, or special Five Elements floor)
struct SpecialCellData {
    int col, row;
    CellType type;
    FengShuiElement terrainElement;
};


// Configuration data for the entire level
struct LevelConfig {
    std::string tmxPath;
    std::string tilesetPath;
    int houseStartCol, houseStartRow; // The starting point at the top-left corner of the grid
    int gridCols, gridRows;           // Total Number of Grid Cells
    std::vector<FurnitureSpawnData> furnitures;
    std::vector<SpecialCellData> specialCells;
    int targetScore = 1200;
};


// Function to retrieve level settings
LevelConfig GetLevel1Config();
// LevelConfig GetLevel2Config();