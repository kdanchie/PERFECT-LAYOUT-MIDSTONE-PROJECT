#include "SceneTestLevel.h"
#include "Feedback.h"

SceneTestLevel::SceneTestLevel() {
    LoadFromConfig(GetLevel1Config());
}

std::string_view SceneTestLevel::get_name() const {
    return "Scene Test Level";
}

void SceneTestLevel::LoadFromConfig(const LevelConfig& config) {
    currentConfig = config;
    if (!level.Load(config.tmxPath, config.tilesetPath)) {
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
            sc.col >= 0 && sc.col < config.gridCols) {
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
    for (const auto& data : config.furnitures) {
        GridFurniture gf;
        gf.name = data.name;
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

void SceneTestLevel::ResetLevel() {
    levelTimer.Reset();
    levelState = LevelState::Playing;
    interact.draggedIndex = -1;
    LoadFromConfig(currentConfig); // Reload the level, and all furniture and grid items will return to their original positions.
}

void SceneTestLevel::DrawInventoryUI() {
    DrawRectangleRec(inventoryPanel, Fade(LIGHTGRAY, 0.9f));
    DrawRectangleLinesEx(inventoryPanel, 2, DARKGRAY);
    DrawText("Inventory", (int)inventoryPanel.x + 10, (int)inventoryPanel.y + 8, 18, BLACK);

    for (int i = 0; i < (int)interact.furnitures.size(); i++) {
        const GridFurniture& f = interact.furnitures[i];

        Rectangle itemBtn = {
            inventoryPanel.x + 10.0f,
            inventoryPanel.y + 35.0f + i * 45.0f,
            inventoryPanel.width - 20.0f,
            40.0f
        };

        // Turns gray once placed; remains white before placement.
        Color btnColor = f.inRoom ? LIGHTGRAY : RAYWHITE;
        DrawRectangleRec(itemBtn, btnColor);
        DrawRectangleLinesEx(itemBtn, 1, DARKBLUE);

        DrawText(
            f.name.c_str(),
            (int)itemBtn.x + 10,
            (int)itemBtn.y + 12,
            16,
            f.inRoom ? DARKGRAY : BLACK
        );
    }
}

void SceneTestLevel::UpdateInventoryUI(Vector2 mousePos) {
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        return;
    }

    for (int i = 0; i < (int)interact.furnitures.size(); i++) {
        // Dynamically calculate the position of the i-th button (each button is 40 high, with a spacing of 5)
        Rectangle itemBtn = {
            inventoryPanel.x + 10.0f,
            inventoryPanel.y + 35.0f + i * 45.0f,
            inventoryPanel.width - 20.0f,
            40.0f
        };

        if (CheckCollisionPointRec(mousePos, itemBtn)) {
            if (!interact.furnitures[i].inRoom) {
                interact.furnitures[i].inRoom = true; // Tap to place furniture on the field.
            }
            break;
        }
    }
}

//adjust the camera when the window is resized
void SceneTestLevel::resize(int width, int height){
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


void SceneTestLevel::update(float time, float dt){
    Vector2 mousePosition = GetMousePosition();                          // For UI
    Vector2 mouseWorld = GetScreenToWorld2D(GetMousePosition(), camera); // For maps and furnitures

    if (levelState != LevelState::Playing) {
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(mouseWorld, restartButton)) {
            ResetLevel();
        }
        return;
    }

    interact.HandleInput(mouseWorld);

    UpdateInventoryUI(mouseWorld);

    const PlacementFeedbackEvent feedback = interact.TakeFeedback();
    if (feedback.type == PlacementFeedback::Positive) {
        GetFeedback().Positive();
    } else if (feedback.type == PlacementFeedback::Negative) {
        GetFeedback().Negative();
    }

    bool allFurniturePlaced = !interact.furnitures.empty();
    for (const GridFurniture& furniture : interact.furnitures) {
        allFurniturePlaced = allFurniturePlaced && furniture.inRoom;
    }
    if (allFurniturePlaced) {
        levelState = LevelState::Success;
        interact.draggedIndex = -1;
        GetFeedback().Success();
        return;
    }

    levelTimer.Update(dt);
    if (levelTimer.IsFinished()) {
        levelState = LevelState::GameOver;
        interact.draggedIndex = -1; // Automatically release the furniture being dragged when the time is up.
        GetFeedback().Failure();
        return;
    }
}


void SceneTestLevel::render(){
    ClearBackground(Color{ 28, 235, 162, 225 });

    if (!level.IsLoaded()) {
        return;
    }

    //apply the camera settings
    BeginMode2D(camera);
    level.Draw();
    interact.DrawGrid();
    
    DrawInventoryUI();
    if (levelState != LevelState::Playing) {

        //POINT CALCULATION FUNCTIONS. GETS CALLED WHEN THE LEVEL ENDS.
        std::vector<Furniture>levelFurniture;                           //puts everything in the level into a vector
        for (int i = 0; i < interact.furnitures.size(); i++) {          
            levelFurniture.push_back(interact.furnitures[i].item);
        }
        totalPoints = COLLISION::FinalPoints(levelFurniture);           //sets total points to sum of furniture points

        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.65f));

        if (levelState == LevelState::Success) {
            DrawText("LEVEL COMPLETE!", 250, 170, 30, GREEN);
        }
        else {

            DrawText("GAME OVER", 300, 170, 30, RED);
            DrawText("Time ran out!", 320, 230, 20, WHITE);
            DrawText(TextFormat("The point total is %d", totalPoints), GetScreenWidth() / 2 - MeasureText("the point total is ___", 20) / 2, 260, 20, BLACK);
        }

        DrawRectangleRec(restartButton, RAYWHITE);
        DrawRectangleLinesEx(restartButton, 2, DARKGRAY);
        DrawText("Restart level", (int)restartButton.x + 50, (int)restartButton.y + 15, 20, BLACK);
    }
    EndMode2D();

    DrawText(TextFormat("Time: %03.0f", levelTimer.GetRemainingTime()), 10, 10, 20, BLACK);

    // Temporarily used to capture world coordinates (displayed in the top-right corner)
    Vector2 mw = GetScreenToWorld2D(GetMousePosition(), camera);
    const char* coordText = TextFormat("World X: %.0f, Y: %.0f", mw.x, mw.y);
    int textWidth = MeasureText(coordText, 20);
    DrawText(coordText, GetScreenWidth() - textWidth - 10, 10, 20, RED);
}