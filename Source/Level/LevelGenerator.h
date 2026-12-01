#pragma once
#include "raylib.h"
#include <tmxlite/Map.hpp>
#include <string>
#include <vector>
#include "Grid.h"
#include "Furniture.h"

// Preliminary announcement
struct GridCell;

class LevelGenerator {
private:
    tmx::Map map;
    Texture2D tilesetTexture{};
    float mapWidth = 0.0f;
    float mapHeight = 0.0f;
    bool mapLoaded = false;

public:
    LevelGenerator() = default;
    ~LevelGenerator();

    // Load TMX maps and corresponding tileset images
    bool Load(const std::string& tmxPath, const std::string& tilesetPath);

    // Draw all Tile layers
    void Draw() const;

    // Information provided for external use (such as by SceneTwoPlus and Camera2D)
    bool IsLoaded() const { return mapLoaded; }
    float GetMapWidth() const { return mapWidth; }
    float GetMapHeight() const { return mapHeight; }
    float GetTileWidth() const { return mapLoaded ? static_cast<float>(map.getTileSize().x) : 0.0f; }
    float GetTileHeight() const { return mapLoaded ? static_cast<float>(map.getTileSize().y) : 0.0f; }

    
    /*static bool LoadLevelData(const std::string& filePath,
        std::vector<std::vector<GridCell>>& outGrid,
        std::vector<Furniture*>& outFurnitureList);*/

private:
    
    /*static CellType MapIntToCellType(int typeCode);
    static FengShuiElement MapStringToElement(const std::string& elementStr);*/
};