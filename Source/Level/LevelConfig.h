#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "FengShuiTypes.h"
#include "Furniture.h"

struct FurnitureSpawnData
{
    std::string name = "Furniture";

    FengShuiElement element = FengShuiElement::None;
    Category category = Rest;

    float tiledX = 0.0f;
    float tiledY = 0.0f;

    int spanCols = 1;
    int spanRows = 1;

    std::uint32_t localTileID = 0;
    std::string imagePath;
};

struct SpecialCellData
{
    int col = 0;
    int row = 0;

    CellType type = CellType::None;
    FengShuiElement terrainElement = FengShuiElement::None;
};

struct LevelConfig
{
    std::string tmxPath;
    std::string levelTestPath;
    std::string tilesetPath;

    int houseStartCol = 5;
    int houseStartRow = 3;

    int gridCols = 10;//15
    int gridRows = 5;//8
    float gridScale = 1.5f;

    std::vector<FurnitureSpawnData> furnitures;
    std::vector<SpecialCellData> specialCells;

    bool loaded = false;

    int targetScore = 1200;
};

// Carrega e prepara automaticamente os dados do level.
LevelConfig LoadLevelConfig(
    const std::string& mapPath,
    const std::string& levelPath
);