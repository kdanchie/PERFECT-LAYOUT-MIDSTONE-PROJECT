#include "SceneTestLevel.h"
#include "Feedback.h"

SceneTestLevel::SceneTestLevel() {
	// call function to load the level config from the tmx and level.tmx files (levelconfig stuff)
    currentConfig = LoadLevelConfig("assets/maps/testmap.tmx","assets/maps/LevelTest.tmx");
    LoadFromConfig(currentConfig);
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
    interact.gridPixel = level.GetTileWidth() * config.gridScale;;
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

    // Unload old furniture textures before clearing to prevent memory leaks
    for (auto& f : interact.furnitures) {
        if (IsTextureValid(f.texture)) {
            UnloadTexture(f.texture);
        }
    }

    // Clear out old furniture and prepare to generate based on the list.
    interact.furnitures.clear();

    float itemSize = interact.gridPixel * 0.95f;
    float itemOffset = (interact.gridPixel - itemSize) / 2.0f;
    float hitboxPadding = itemSize * 0.1f;
    float hitboxOffset = hitboxPadding / 2.0f;

    // Generate furniture one by one according to the list in the configuration file.
    for (const auto& data : config.furnitures) {
        GridFurniture gf;
        gf.name = data.name;


       /* gf.col = data.col;
        gf.row = data.row;*/
        gf.col = static_cast<int>(data.tiledX);
        gf.row = static_cast<int>(data.tiledY);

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

        gf.texture = LoadTexture(data.imagePath.c_str());
		gf.inRoom = false;

        interact.furnitures.push_back(gf);
    }
    
    resize(GetScreenWidth(), GetScreenHeight());// Fit the map to the screen
    interact.RecalculateScores();               // Ensure that the initial score and furniture points are both reset to zero.
}

void SceneTestLevel::ResetLevel() {
    totalPoints = 0;
    levelTimer.Reset();
    levelState = LevelState::Playing;
    interact.draggedIndex = -1;
    inventoryScroll = 0.0f; // Reset scroll position
    displayImpurity = 1.0f;
    LoadFromConfig(currentConfig); // Reload the level, and all furniture and grid items will return to their original positions.
}

void SceneTestLevel::DrawInventoryUI() {
    DrawRectangleRec(inventoryPanel, Fade(LIGHTGRAY, 0.9f));
    DrawRectangleLinesEx(inventoryPanel, 2, DARKGRAY);
    DrawText("Inventory", (int)inventoryPanel.x + 10, (int)inventoryPanel.y + 8, 18, BLACK);

    // Convert the world coordinates of the cropping area to screen coordinates.
    Vector2 clipTopLeft = GetWorldToScreen2D({ inventoryPanel.x, inventoryPanel.y + 35.0f }, camera);
    Vector2 clipBottomRight = GetWorldToScreen2D({ inventoryPanel.x + inventoryPanel.width, inventoryPanel.y + inventoryPanel.height }, camera);

    BeginScissorMode(
        (int)clipTopLeft.x,
        (int)clipTopLeft.y,
        (int)(clipBottomRight.x - clipTopLeft.x),
        (int)(clipBottomRight.y - clipTopLeft.y)
    );

    for (int i = 0; i < (int)interact.furnitures.size(); i++) {
        const GridFurniture& f = interact.furnitures[i];

        Rectangle itemBtn = {
            inventoryPanel.x + 10.0f,
            inventoryPanel.y + 35.0f + i * 45.0f - inventoryScroll,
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
    EndScissorMode();
}

void SceneTestLevel::UpdateInventoryUI(Vector2 mousePos) {
    // Calculate the maximum scrollable height (each button is 40 high + 5 spacing = 45; the header takes up 35)
    float visibleHeight = inventoryPanel.height - 35.0f;
    float contentHeight = interact.furnitures.size() * 45.0f;
    float maxScroll = contentHeight - visibleHeight;
    if (maxScroll < 0.0f) {
        maxScroll = 0.0f;
    }
    // Allow scrolling with the mouse wheel only when the mouse is over the storage box.
    if (CheckCollisionPointRec(mousePos, inventoryPanel)) {
        inventoryScroll -= GetMouseWheelMove() * 30.0f;
    }
    // Limit Scroll Range
    if (inventoryScroll < 0.0f) inventoryScroll = 0.0f;
    if (inventoryScroll > maxScroll) inventoryScroll = maxScroll;
    // Click the button to move the furniture into the room
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        return;
    }
    // Restrict the clickable area to the visible portion of the button to prevent clicking on parts that are clipped or hidden.
    Rectangle listArea = {
        inventoryPanel.x,
        inventoryPanel.y + 35.0f,
        inventoryPanel.width,
        inventoryPanel.height - 35.0f
    };
    if (!CheckCollisionPointRec(mousePos, listArea)) {
        return;
    }

    for (int i = 0; i < (int)interact.furnitures.size(); i++) {
        // Dynamically calculate the position of the i-th button (each button is 40 high, with a spacing of 5)
        Rectangle itemBtn = {
            inventoryPanel.x + 10.0f,
            inventoryPanel.y + 35.0f + i * 45.0f - inventoryScroll,
            inventoryPanel.width - 20.0f,
            40.0f
        };

        if (CheckCollisionPointRec(mousePos, itemBtn)) {
            if (!interact.furnitures[i].inRoom) {
                auto& f = interact.furnitures[i];
                f.inRoom = true;

                // Initiate drag and mark as pulled from the storage compartment
                interact.draggedIndex = i;
                interact.draggedFromInventory = true;

                // Position the mouse exactly in the center of the furniture.
                interact.offsetX = f.item.object.width / 2.0f;
                interact.offsetY = f.item.object.height / 2.0f;
                f.item.object.x = mousePos.x - interact.offsetX;
                f.item.object.y = mousePos.y - interact.offsetY;
            }
            break;
        }
    }
}

void SceneTestLevel::CalculateFinalPoints(){                   //POINT CALCULATION FUNCTIONS. GETS CALLED WHEN THE LEVEL ENDS.
    std::vector<Furniture>levelFurniture;                      //puts everything in the level into a vector
    for (int i = 0; i < interact.furnitures.size(); i++) {
        if (interact.furnitures[i].inRoom) {
            levelFurniture.push_back(interact.furnitures[i].item);
        }
    }
    totalPoints = COLLISION::FinalPoints(levelFurniture);      //sets total points to sum of furniture points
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

    // Calculate the current ratio of the Impurity value.
    float progress = (float)interact.totalScore / (float)currentConfig.targetScore;
    float targetImpurity = std::clamp(1.0f - progress, 0.0f, 1.0f);

    float smoothSpeed = 5.0f;
    displayImpurity += (targetImpurity - displayImpurity) * smoothSpeed * dt;

    Vector2 mousePosition = GetMousePosition();                          // For UI
    Vector2 mouseWorld = GetScreenToWorld2D(GetMousePosition(), camera); // For maps and furnitures

    if (levelState != LevelState::Playing) {
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(mouseWorld, restartButton)) {
            ResetLevel();            
        }
        return;
    }
    // If dragging furniture and the left mouse button is released within the storage box area -> Retract the storage box.
    if (interact.draggedIndex != -1 && IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
        if (CheckCollisionPointRec(mouseWorld, inventoryPanel)) {
            interact.furnitures[interact.draggedIndex].inRoom = false;
            interact.RecalculateScores();
            interact.draggedIndex = -1;
            interact.draggedFromInventory = false;
        }
    }
    // Handle dragging and dropping within the room.
    interact.HandleInput(mouseWorld);
    // Next, handle the rollers on the storage bins and the pull-out furniture.
    UpdateInventoryUI(mouseWorld);

    const PlacementFeedbackEvent feedback = interact.TakeFeedback();
    if (feedback.type == PlacementFeedback::Positive) {
        GetFeedback().Positive();
    }
    else if (feedback.type == PlacementFeedback::Negative) {
        GetFeedback().Negative();
    }

    bool allFurniturePlaced = true;
    for (int i = 0; i < (int)interact.furnitures.size(); i++) {
        if (!interact.furnitures[i].inRoom) {
            allFurniturePlaced = false;
            break;
        }
    }

    // Check if the score meets the requirement,all furnitures are placed and no furniture is under dragging,if all yes,pass immediately
    if (allFurniturePlaced && interact.draggedIndex == -1 && interact.totalScore >= currentConfig.targetScore) {
        levelState = LevelState::Success;
        CalculateFinalPoints();
        return;
    }

    levelTimer.Update(dt);
    if (levelTimer.IsFinished()) {
        levelState = LevelState::GameOver;
        interact.draggedIndex = -1; // Automatically release the furniture being dragged when the time is up.
        CalculateFinalPoints();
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
    Rectangle barBg = { 150, 12, 200, 18 };
    Rectangle barFill = { barBg.x, barBg.y, barBg.width * displayImpurity, barBg.height };
    // Paint the base color (cleansed empty slots)
    DrawRectangleRec(barBg, DARKGRAY);
    // Draw the remaining Corruption value (purple)
    DrawRectangleRec(barFill, PURPLE);
    // Draw the outer frame
    DrawRectangleLinesEx(barBg, 2, BLACK);
    DrawText(TextFormat("Impurity: %.0f%%", displayImpurity * 100.0f), (int)barBg.x + 210, 12, 18, BLACK);

    DrawText(TextFormat("Time: %03.0f", levelTimer.GetRemainingTime()), 10, 10, 20, BLACK);

    if (levelState != LevelState::Playing) {

        Vector2 topLeft = GetScreenToWorld2D({ 0.0f, 0.0f }, camera);
        Vector2 bottomRight = GetScreenToWorld2D({ (float)GetScreenWidth(), (float)GetScreenHeight() }, camera);

        DrawRectangleRec(
            { topLeft.x, topLeft.y, bottomRight.x - topLeft.x, bottomRight.y - topLeft.y },
            Fade(BLACK, 0.65f)
        );

        if (levelState == LevelState::Success) {
            DrawText("LEVEL COMPLETE!", 250, 170, 30, GREEN);
        }
        else {
            DrawText("GAME OVER", 300, 170, 30, RED);
            DrawText("Time ran out!", 320, 230, 20, WHITE);
        }

        const char* scoreText = TextFormat("Your point is %d", totalPoints);
        DrawText(scoreText, (int)(level.GetMapWidth() / 2.0f) - MeasureText(scoreText, 20) / 2, 260, 20, WHITE);

        DrawRectangleRec(restartButton, RAYWHITE);
        DrawRectangleLinesEx(restartButton, 2, DARKGRAY);
        DrawText("Restart level", (int)restartButton.x + 50, (int)restartButton.y + 15, 20, BLACK);
    }
    interact.DrawDraggedFurniture();
    EndMode2D();

   

    // Temporarily used to capture world coordinates (displayed in the top-right corner)
    Vector2 mw = GetScreenToWorld2D(GetMousePosition(), camera);
    const char* coordText = TextFormat("World X: %.0f, Y: %.0f", mw.x, mw.y);
    int textWidth = MeasureText(coordText, 20);
    DrawText(coordText, GetScreenWidth() - textWidth - 10, 10, 20, RED);
}