
#pragma once

#include "Scene.h"
#include "raylib.h"
#include "Furniture.h"
#include "Interaction.h"
#include <tmxlite/Map.hpp>
#include <tmxlite/TileLayer.hpp>


class SceneTwoPlus : public Scene
{
private:
    tmx::Map map;
    Texture2D tilesetTexture{};

    Camera2D camera{};

    float mapWidth = 0;
    float mapHeight = 0;

    bool mapLoaded = false;

    //=======Grid Stuff========
    Interaction interact{ 15, 8 };

public:

    SceneTwoPlus()
    {
        //load the tmx map
        mapLoaded = map.load("assets/maps/testmap.tmx");

        if (!mapLoaded)
        {
            TraceLog(LOG_ERROR, "Could not load map");
            return;
        }

        //get the tilesets used by the map
        const auto& tilesets = map.getTilesets();

        if (tilesets.empty())
        {
            TraceLog(LOG_ERROR, "No tileset found!");
            mapLoaded = false;
            return;
        }

        //load the tileset image
        tilesetTexture = LoadTexture("assets/maps/tileset.png");

        if (!IsTextureValid(tilesetTexture))
        {
            TraceLog(LOG_ERROR, "Could not load tileset!");
            mapLoaded = false;
            return;
        }

        //calculate the map size in pixels
        const auto mapSize = map.getTileCount();
        const auto tileSize = map.getTileSize();

        mapWidth = (float)(mapSize.x * tileSize.x);
        mapHeight = (float)(mapSize.y * tileSize.y);

        //=======Grid Stuff========
        int houseStartCol = 5;
        int houseStartRow = 3;

        interact.gridPixel = (float)tileSize.x;
        interact.startX = (float)(houseStartCol * tileSize.x);
        interact.startY = (float)(houseStartRow * tileSize.y);

        int numToGenerate = 9;

        for (int i = 0; i < numToGenerate; i++) {
            int randomAttr = GetRandomValue(0, 4);
           //int randomCol = GetRandomValue(0, interact.gridCols - 1);
           //int randomRow = GetRandomValue(0, interact.gridRows - 1);

            //Rrandomly generate different furniture sizes such as 1x1 or 1x2.
            int sCols = GetRandomValue(1, 2);
            int sRows = GetRandomValue(1, 2);

            // Boundary limits must deduct furniture dimensions
            int randomCol = GetRandomValue(0, interact.gridCols - sCols);
            int randomRow = GetRandomValue(0, interact.gridRows - sRows);

            while (interact.IsAreaOccupied(randomCol, randomRow, sCols, sRows)) {
                randomCol = GetRandomValue(0, interact.gridCols - sCols);
                randomRow = GetRandomValue(0, interact.gridRows - sRows);
            }

            GridFurniture gf;
            gf.col = randomCol;
            gf.row = randomRow;
            gf.item = Furniture(Attribute(randomAttr), Category::Electric, 0, 0, 50, 50);

            gf.item.rotationAngle = 0;

            float itemSize = interact.gridPixel * 0.8f;
            float itemOffset = (interact.gridPixel - itemSize) / 2.0f;

            gf.item.object =
            {
                interact.startX + (gf.col * interact.gridPixel) + itemOffset,
                interact.startY + (gf.row * interact.gridPixel) + itemOffset,
                itemSize,
                itemSize
            };

            float hitboxPadding = itemSize * 0.1f;
            float hitboxOffset = hitboxPadding / 2.0f;

            gf.item.hitbox =
            {
                gf.item.object.x - hitboxOffset,
                gf.item.object.y - hitboxOffset,
                itemSize + hitboxPadding,
                itemSize + hitboxPadding
            };

            interact.furnitures.push_back(gf);
        }

        //fit the map to the screen
        resize(GetScreenWidth(), GetScreenHeight());
    }


    ~SceneTwoPlus()
    {
        if (IsTextureValid(tilesetTexture))
            UnloadTexture(tilesetTexture);
    }

    std::string_view get_name() const override
    {
        return "Scene Two Plus";
    }

    //adjust the camera when the window is resized
    void resize(int width, int height) override
    {
        if (mapWidth <= 0 || mapHeight <= 0)
            return;

        //calculate the zoom needed to fit the map
        float zoomX = (float)width / mapWidth;
        float zoomY = (float)height / mapHeight;

        //keep the camera centered on the map
        camera.target = { mapWidth / 2.0f, mapHeight / 2.0f };
        camera.offset = { width / 2.0f, height / 2.0f };
        camera.rotation = 0.0f;

        //use the smaller zoom to keep the whole map visible
        camera.zoom = (zoomX < zoomY) ? zoomX : zoomY;
    }


    void update(float time, float dt) override
    {
        //=======Grid Stuff========
        Vector2 mouseWorld = GetScreenToWorld2D(GetMousePosition(), camera);

        interact.HandleInput(mouseWorld);
    }


    void render() override
    {
        ClearBackground(Color{ 28, 235, 162, 225 });

        if (!mapLoaded)
            return;

        //get tileset and tile size information
        const auto& tileset = map.getTilesets()[0];

        const auto tileSize = map.getTileSize();
        const auto sourceTileSize = tileset.getTileSize();

        //calculate how many tiles fit in one row of the tileset image
        int columns = tilesetTexture.width / sourceTileSize.x;

        if (columns <= 0)
            return;

        //apply the camera settings
        BeginMode2D(camera);

        //go through all map layers
        for (const auto& layer : map.getLayers())
        {
            //skip layers that are not tile layers
            if (layer->getType() != tmx::Layer::Type::Tile)
                continue;

            //get the tiles from the current layer
            const auto& tileLayer =
                layer->getLayerAs<tmx::TileLayer>();

            const auto& tiles = tileLayer.getTiles();
            const auto layerSize = tileLayer.getSize();

            //go through every tile position in the layer
            for (unsigned int y = 0; y < layerSize.y; y++)
            {
                for (unsigned int x = 0; x < layerSize.x; x++)
                {
                    //get the tile index from its x/y position
                    int index = x + y * layerSize.x;

                    if (index >= tiles.size())
                        continue;

                    //get the tile id
                    unsigned int id = tiles[index].ID;

                    //skip empty tiles and tiles outside this tileset
                    if (id == 0 || id < tileset.getFirstGID())
                        continue;

                    //convert the global id to a local tileset id
                    int localID = id - tileset.getFirstGID();

                    //find the tile s position inside the tileset image
                    Rectangle source = { (float)((localID % columns) * sourceTileSize.x), (float)((localID / columns) * sourceTileSize.y), (float)sourceTileSize.x,(float)sourceTileSize.y };

                    //set where the tile should appear on the map
                    Rectangle destination = { (float)(x * tileSize.x), (float)(y * tileSize.y), (float)tileSize.x, (float)tileSize.y };

                    //draw the selected tile at its map position
                    DrawTexturePro(tilesetTexture, source, destination, { 0, 0 }, 0.0f, WHITE);
                }
            }
        }

        interact.DrawGrid();

        EndMode2D();
    }
};


struct SceneTwoPlusFactory : public SceneFactory
{
    std::unique_ptr<Scene> create() override
    {
        return std::make_unique<SceneTwoPlus>();
    }
};
