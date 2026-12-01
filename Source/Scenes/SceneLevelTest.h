
#pragma once
#include "Scene.h"
#include "raylib.h"
#include "Furniture.h"
#include "Interaction.h"
#include "LevelGenerator.h"
#include "LevelConfig.h"


class SceneLevelTest : public Scene
{
private:
    LevelGenerator level; // 
    Camera2D camera{};

    //=======Grid Stuff========
    Interaction interact{ 1, 1 };
    void LoadFromConfig(const LevelConfig& config)
    {
        if (!level.Load(config.tmxPath, config.tilesetPath))
        {
            return;
        }

        // Dynamically adjust grid size and position
        interact.InitialGrid(config.gridCols, config.gridRows);
        interact.gridPixel = level.GetTileWidth();
        interact.startX = config.houseStartCol * level.GetTileWidth();
        interact.startY = config.houseStartRow * level.GetTileHeight();

        // Apply special cells (e.g., doors, windows) from the level config to the grid
        for (int i = 0; i < config.specialCells.size(); i++)
        {
            // Safety check: make sure the cell is inside the grid bounds
            SpecialCellData sc = config.specialCells[i]; // 
            if (sc.row >= 0 && sc.row < config.gridRows &&
                sc.col >= 0 && sc.col < config.gridCols)
            {
                interact.cells[sc.row][sc.col].cellType = sc.type;
            }
        }


        // Clear out old furniture and prepare to generate based on the list.
        interact.furnitures.clear();

        float itemSize = interact.gridPixel * 0.8f;
        float itemOffset = (interact.gridPixel - itemSize) / 2.0f;
        float hitboxPadding = itemSize * 0.1f;
        float hitboxOffset = hitboxPadding / 2.0f;

        // Generate furniture one by one according to the list in the configuration file.
        for (const auto& data : config.furnitures)
        {
            GridFurniture gf;
            gf.col = data.col;
            gf.row = data.row;
            gf.spanCols = data.spanCols;
            gf.spanRows = data.spanRows;

            gf.item = Furniture(data.element, data.category, 0, 0, 50, 50);
            gf.item.rotationAngle = 0;

            float actualWidth = (gf.spanCols * interact.gridPixel) - (itemOffset * 2.0f);
            float actualHeight = (gf.spanRows * interact.gridPixel) - (itemOffset * 2.0f);

            gf.item.object = {
                interact.startX + (gf.col * interact.gridPixel) + itemOffset,
                interact.startY + (gf.row * interact.gridPixel) + itemOffset,
                actualWidth,
                actualHeight
            };

            gf.item.hitbox = {
                gf.item.object.x - hitboxOffset,
                gf.item.object.y - hitboxOffset,
                actualWidth + hitboxPadding,
                actualHeight + hitboxPadding
            };

            interact.furnitures.push_back(gf);
        }
        //fit the map to the screen
        resize(GetScreenWidth(), GetScreenHeight());
    }
public:

    SceneLevelTest(){
        LoadFromConfig(GetLevel1Config());
    }


    ~SceneLevelTest() = default;
    
    std::string_view get_name() const override
    {
        return "Scene Level Test";
    }

    //adjust the camera when the window is resized
    void resize(int width, int height) override{
        float mapWidth = level.GetMapWidth();
        float mapHeight = level.GetMapHeight();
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


    void update(float time, float dt) override{
        //=======Grid Stuff========
        Vector2 mouseWorld = GetScreenToWorld2D(GetMousePosition(), camera);

        interact.HandleInput(mouseWorld);
    }


    void render() override{
        ClearBackground(Color{ 28, 235, 162, 225 });

        if (!level.IsLoaded())
            return;

        //apply the camera settings
        BeginMode2D(camera);

        level.Draw();

        interact.DrawGrid();
       
        EndMode2D();
    }
};


struct SceneLevelTestFactory : public SceneFactory
{
    std::unique_ptr<Scene> create() override
    {
        return std::make_unique<SceneLevelTest>();
    }
};
