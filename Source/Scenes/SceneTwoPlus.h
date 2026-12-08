#pragma once

#include "Scene.h"
#include "Furniture.h"
#include "Interaction.h"
#include "LevelConfig.h"

#include <raylib.h>

#include <tmxlite/Map.hpp>
#include <tmxlite/TileLayer.hpp>
#include <tmxlite/Tileset.hpp>

#include <algorithm>
#include <cstdint>
#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>
#include <cmath>

class SceneTwoPlus : public Scene
{
private:
    tmx::Map map;

    Texture2D tilesetTexture{};

    LevelConfig levelConfig;

    Camera2D camera{};

    float mapWidth = 0;
    float mapHeight = 0;

    bool mapLoaded = false;

    Interaction interact{ 15, 8 };

    // Store furniture textures using their image paths.
    std::unordered_map<std::string, Texture2D> furnitureTextures;

private:

    // Load the main map.
    void LoadMap()
    {
        mapLoaded = map.load(levelConfig.tmxPath);

        if (!mapLoaded)
        {
            TraceLog(LOG_ERROR, "Could not load main map!");
            return;
        }

        tilesetTexture = LoadTexture(levelConfig.tilesetPath.c_str());

        if (!IsTextureValid(tilesetTexture))
        {
            TraceLog(LOG_ERROR, "Could not load map tileset!");
            mapLoaded = false;
            return;
        }

        const auto mapSize = map.getTileCount();
        const auto tileSize = map.getTileSize();

        mapWidth = static_cast<float>(mapSize.x * tileSize.x);
        mapHeight = static_cast<float>(mapSize.y * tileSize.y);
    }

    // Load the furniture PNG directly from Tiled.
    Texture2D* LoadFurnitureTexture(const FurnitureSpawnData& data)
    {
        // Check if this image was already loaded.
        auto found = furnitureTextures.find(data.imagePath);

        if (found != furnitureTextures.end())
            return &found->second;

        if (data.imagePath.empty())
            return nullptr;

        // Load the complete furniture image.
        Texture2D texture = LoadTexture(data.imagePath.c_str());

        if (!IsTextureValid(texture))
        {
            TraceLog(LOG_ERROR, "a porra da imagem n ta carregando: %s", data.imagePath.c_str() );
            return nullptr;
        }

        // Store the texture to avoid loading it again.
        auto result = furnitureTextures.emplace(data.imagePath, texture);
        return &result.first->second;
    }

    // Create furniture using LevelConfig data.
    void LoadFurniture()
    {
        for (const FurnitureSpawnData& data : levelConfig.furnitures)
        {
            Texture2D* texture = LoadFurnitureTexture(data);

            if (!texture)
            {
                TraceLog(LOG_WARNING, "Could not load furniture: %s",
                    data.name.c_str());
                continue;
            }

            int spanCols = std::max(1, data.spanCols);
            int spanRows = std::max(1, data.spanRows);

            
            // Temporary conversion used to fit LevelTest furniture position into the game grid. This will be removed when furniture is spawned in the inventory instead of directly on the map

            // Convert LevelTest position to the game grid.
            // LevelTest is 17x10 and the game grid is 15x8.
            const float scaleX = 15.0f / 17.0f;
            const float scaleY = 8.0f / 10.0f;

            int col = static_cast<int>( std::floor((data.tiledX / 32.0f) * scaleX));
            int row = static_cast<int>( std::floor((data.tiledY / 32.0f) * scaleY));

            spanCols = std::clamp(static_cast<int>(std::round(spanCols * scaleX)), 1, interact.gridCols);

            spanRows = std::clamp(static_cast<int>(std::round(spanRows * scaleY)), 1, interact.gridRows);

            col = std::clamp(col, 0, interact.gridCols - spanCols);
            row = std::clamp(row, 0, interact.gridRows - spanRows);

            float width = interact.gridPixel * spanCols * 0.8f;
            float height = interact.gridPixel * spanRows * 0.8f;

            float cellX = interact.startX + col * interact.gridPixel;
            float cellY = interact.startY + row * interact.gridPixel;

            float offsetX = (interact.gridPixel * spanCols - width) / 2.0f;
            float offsetY = (interact.gridPixel * spanRows - height) / 2.0f;

            float posX = cellX + offsetX;
            float posY = cellY + offsetY;

            GridFurniture gf;

            gf.name = data.name;
            gf.col = col;
            gf.row = row;
            gf.spanCols = spanCols;
            gf.spanRows = spanRows;
            gf.inRoom = true;

            gf.item = Furniture(data.element, data.category, posX, posY, width, height);
            gf.item.furnitureTexture = *texture;
            gf.item.object = {posX, posY, width, height};

            float padding = width * 0.1f;
            gf.item.hitbox = { posX - padding / 2.0f, posY - padding / 2.0f, width + padding, height + padding};

            interact.furnitures.push_back(gf);

            std::cout<< "Furniture: " << data.name << " | Element: " << GetElementName(data.element) << " | Position: " << col << ", " << row << " | Size: " << spanCols << "x" << spanRows << '\n';}
            std::cout << "Total furniture: " << interact.furnitures.size() << '\n';}

    // Draw the main map.
    void DrawMap()
    {
        if (!mapLoaded)
            return;

        const auto& tilesets = map.getTilesets();

        if (tilesets.empty())
            return;

        const auto& tileset = tilesets.front();

        const auto tileSize = map.getTileSize();
        const auto sourceTileSize = tileset.getTileSize();

        int columns = tilesetTexture.width / sourceTileSize.x;

        if (columns <= 0)
            return;

        for (const auto& layer : map.getLayers())
        {
            if (layer->getType() != tmx::Layer::Type::Tile)
                continue;

            const auto& tileLayer = layer->getLayerAs<tmx::TileLayer>();

            const auto& tiles = tileLayer.getTiles();
            const auto layerSize = tileLayer.getSize();

            for (unsigned int y = 0; y < layerSize.y; y++)
            {
                for (unsigned int x = 0; x < layerSize.x; x++)
                {
                    int index = x + y * layerSize.x;

                    if (index >= tiles.size())
                        continue;

                    std::uint32_t id = tiles[index].ID;

                    if (id == 0 || id < tileset.getFirstGID())
                        continue;

                    int localID = id - tileset.getFirstGID();

                    Rectangle source{static_cast<float>((localID % columns) * sourceTileSize.x), static_cast<float>((localID / columns) * sourceTileSize.y), static_cast<float>(sourceTileSize.x), static_cast<float>(sourceTileSize.y)};
                    Rectangle destination{static_cast<float>(x * tileSize.x), static_cast<float>(y * tileSize.y), static_cast<float>(tileSize.x), static_cast<float>(tileSize.y)};
                    DrawTexturePro(tilesetTexture, source, destination, { 0, 0 }, 0.0f, WHITE);
                }
            }
        }
    }

public:

    SceneTwoPlus()
    {
        // Get all level information.
        levelConfig = GetLevel1Config();

        // Load main map.
        LoadMap();

        // Initialize interaction grid.
        interact.InitialGrid(levelConfig.gridCols, levelConfig.gridRows);

        interact.gridCols = levelConfig.gridCols;
        interact.gridRows = levelConfig.gridRows;

        // Only use map tile size when the map loaded successfully.
        if (mapLoaded)
        {
            const auto tileSize = map.getTileSize();

            interact.gridPixel = static_cast<float>(tileSize.x);
            interact.startX = static_cast<float>(levelConfig.houseStartCol * tileSize.x);
            interact.startY = static_cast<float>(levelConfig.houseStartRow * tileSize.y);
        }

        // Load doors and furniture information from LevelConfig.
        for (const SpecialCellData& cell : levelConfig.specialCells)
        {
            if (cell.col < 0 || cell.row < 0 ||
                cell.col >= interact.gridCols ||
                cell.row >= interact.gridRows)
                continue;

            interact.cells[cell.row][cell.col].cellType = cell.type;
            interact.cells[cell.row][cell.col].terrainElement = cell.terrainElement;
        }

        // Create furniture from LevelConfig.
        LoadFurniture();

        // Fit map to screen.
        resize(GetScreenWidth(), GetScreenHeight());
    }

    ~SceneTwoPlus() override
    {
        if (IsTextureValid(tilesetTexture))
            UnloadTexture(tilesetTexture);

        for (auto& pair : furnitureTextures)
        {
            if (IsTextureValid(pair.second))
                UnloadTexture(pair.second);
        }
    }

    std::string_view get_name() const override
    {
        return "Scene Two Plus";
    }

    void resize(int width, int height) override
    {
        if (mapWidth <= 0 || mapHeight <= 0)
            return;

        float zoomX = static_cast<float>(width) / mapWidth;
        float zoomY = static_cast<float>(height) / mapHeight;

        camera.target = { mapWidth / 2.0f, mapHeight / 2.0f};
        camera.offset = { width / 2.0f, height / 2.0f};

        camera.rotation = 0.0f;
        camera.zoom = std::min(zoomX, zoomY);
    }

    void update(float time, float dt) override
    {
        (void)time;
        (void)dt;
        Vector2 mouseWorld = GetScreenToWorld2D(GetMousePosition(),camera);
        interact.HandleInput(mouseWorld);
    }

    void render() override
    {
        ClearBackground(DARKGRAY);

        if (!mapLoaded)
            return;

        BeginMode2D(camera);
        DrawMap();


        // Draw grid, doors and furniture.
        interact.DrawGrid();
        EndMode2D();
    }
};

struct SceneTwoPlusFactory : public SceneFactory
{
    std::unique_ptr<Scene> create() override{return std::make_unique<SceneTwoPlus>(); }
};

 