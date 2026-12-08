
#pragma once
#include "Scene.h"
#include "raylib.h"
#include "Furniture.h"
#include "Interaction.h"
#include "LevelGenerator.h"
#include "Feedback.h"


class SceneTwoPlus : public Scene
{
private:
    LevelGenerator level; // 
    Camera2D camera{};

    //=======Grid Stuff========
    Interaction interact{ 15, 8 };
    int totalPoints = 0;

public:

    SceneTwoPlus()
    {
        //load the tmx map
        if (!level.Load("assets/maps/testmap.tmx", "assets/maps/tileset.png"))
        {
            return;
        }

        //=======Grid Stuff========
        int houseStartCol = 5;
        int houseStartRow = 3;

        interact.gridPixel = level.GetTileWidth();
        interact.startX = houseStartCol * level.GetTileWidth();
        interact.startY = houseStartRow * level.GetTileHeight();

        int numToGenerate = 9;

        for (int i = 0; i < numToGenerate; i++) {
            int randomAttr = GetRandomValue(1, 5);
          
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
            gf.spanCols = sCols; // Remember how many grid spaces wide this piece of furniture is.
            gf.spanRows = sRows; // Remember how many grid spaces high this piece of furniture is.
            gf.item = Furniture((FengShuiElement)randomAttr, Category::Electric, 0, 0, 50, 50);
            gf.item.rotationAngle = 0;

            float itemSize = interact.gridPixel * 0.8f;
            float itemOffset = (interact.gridPixel - itemSize) / 2.0f;
            float actualWidth = (sCols * interact.gridPixel) - (itemOffset * 2.0f);
            float actualHeight = (sRows * interact.gridPixel) - (itemOffset * 2.0f);

            gf.item.object = {
                interact.startX + (gf.col * interact.gridPixel) + itemOffset,
                interact.startY + (gf.row * interact.gridPixel) + itemOffset,
                actualWidth,
                actualHeight
            };

            float hitboxPadding = itemSize * 0.1f;
            float hitboxOffset = hitboxPadding / 2.0f;

            gf.item.hitbox =
            {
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


    ~SceneTwoPlus() = default;
    
    std::string_view get_name() const override
    {
        return "Scene Two Plus";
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

        const PlacementFeedbackEvent feedback = interact.TakeFeedback();
        if (feedback.type == PlacementFeedback::Positive) {
            GetFeedback().Positive();
        } else if (feedback.type == PlacementFeedback::Negative) {
            GetFeedback().Negative();
        }

        std::vector<Furniture>levelFurniture;
        for (int i = 0; i < 9; i++) {
            levelFurniture.push_back(interact.furnitures[i].item);
        }

        totalPoints = COLLISION::FinalPoints(levelFurniture); 
        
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
        
        if (IsKeyPressed(KEY_SPACE)) {
            DrawText(TextFormat("The point total is %d", totalPoints), GetScreenWidth() / 2 - MeasureText("the point total is num", 20) / 2, 40 / 2 + 30, 20, BLACK);
        }
    }
};


struct SceneTwoPlusFactory : public SceneFactory
{
    std::unique_ptr<Scene> create() override
    {
        return std::make_unique<SceneTwoPlus>();
    }
};
