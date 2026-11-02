#pragma once
#include "Scene.h"
#include "Furniture.h"
#include <cmath> // need std::floor
#include <algorithm> // need std::clamp
#include <vector>

// Used to remember which "cell" the furniture was placed in.
struct GridFurniture {
    Furniture item;
    int col = 0;
    int row = 0;
};

class SceneFour : public Scene {
	//PUT VARIABLES HERE, OUTSIDE OF ANY SCOPE (refer to SceneOne for any examples)
private:
    std::vector<GridFurniture> furnitures;  // An array storing all furniture on a grid
    int draggedIndex = -1;                  // Record the index of the furniture currently being dragged (-1 means none).
	float offsetX = 0.0f;
	float offsetY = 0.0f;
    
    // Grid size setting (can be changed according to level)
    int gridCols = 5;       // X-axis number of divisions
    int gridRows = 5;       // Y-axis number of divisions

    // These variables are calculated dynamically for each frame and are no longer given fixed absolute values.
    float gridSize = 0.0f; 
    float startX = 0.0f;
    float startY = 0.0f;

    // Check if logical grid positions (col, row) overlap.
    bool IsGridOccupied(int col, int row, int ignoreIndex = -1) {
        for (int i = 0; i < furnitures.size(); i++) {
            if (i == ignoreIndex) continue;
            if (furnitures[i].col == col && furnitures[i].row == row) {
                return true;
            }
        }
        return false;
    }

    // Update dynamic mesh size and starting point
    void UpdateGridMetrics() {
        // Make the grid occupy 80% of the shortest side of the viewport to achieve dynamic scaling.
        float minScreenSize = std::min(GetScreenWidth(), GetScreenHeight());
        gridSize = (minScreenSize * 0.8f) / std::max(gridCols, gridRows);

        float gridTotalWidth = gridCols * gridSize;
        float gridTotalHeight = gridRows * gridSize;
        startX = (GetScreenWidth() - gridTotalWidth) / 2.0f;
        startY = (GetScreenHeight() - gridTotalHeight) / 2.0f;
    }

public:
	SceneFour() {
        UpdateGridMetrics();
        int numToGenerate = 5;

        for (int i = 0; i < numToGenerate; i++) {
            int randomAttr = GetRandomValue(1, 2);
            int randomCol = GetRandomValue(0, gridCols - 1);
            int randomRow = GetRandomValue(0, gridRows - 1);

            while (IsGridOccupied(randomCol, randomRow)) {
                randomCol = GetRandomValue(0, gridCols - 1);
                randomRow = GetRandomValue(0, gridRows - 1);
            }

            GridFurniture gf;
            gf.col = randomCol;
            gf.row = randomRow;
            gf.item = Furniture(randomAttr, 0, 0, 0, 50, 50);
            furnitures.push_back(gf);
        }
        resize(GetScreenWidth(), GetScreenHeight());
	}
	~SceneFour() = default;

	std::string_view get_name() const override { return "Scene Four"; }

	void resize(int width, int height) override {
        // The grid is only recalculated when the viewport is resized by the player.
        UpdateGridMetrics();

        // Based on the new grid size, reposition the pixel coordinates of all furniture and the Hitbox size at once.
        float itemSize = gridSize * 0.8f;
        float itemOffset = (gridSize - itemSize) / 2.0f;
        for (int i = 0; i < furnitures.size(); i++) {
            furnitures[i].item.object.x = startX + (furnitures[i].col * gridSize) + itemOffset;
            furnitures[i].item.object.y = startY + (furnitures[i].row * gridSize) + itemOffset;
            furnitures[i].item.object.width = itemSize;
            furnitures[i].item.object.height = itemSize;

            // Hitbox updates simultaneously
            float hitboxPadding = itemSize * 0.1f;
            float hitboxOffset = hitboxPadding / 2.0f;

            furnitures[i].item.hitbox.width = itemSize + hitboxPadding;
            furnitures[i].item.hitbox.height = itemSize + hitboxPadding;
            furnitures[i].item.hitbox.x = furnitures[i].item.object.x - hitboxOffset;
            furnitures[i].item.hitbox.y = furnitures[i].item.object.y - hitboxOffset;
        }
    }
	void update(float time, float dt) override {
        Vector2 mousePos = GetMousePosition();

        float itemSize = gridSize * 0.8f;
        float itemOffset = (gridSize - itemSize) / 2.0f;

        // Drag detection
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            for (int i = furnitures.size() - 1; i >= 0; i--) {
                if (CheckCollisionPointRec(mousePos, furnitures[i].item.object)) {
                    draggedIndex = i;
                    offsetX = mousePos.x - furnitures[i].item.object.x;
                    offsetY = mousePos.y - furnitures[i].item.object.y;
                    break;
                }
            }
        }

        // Alignment during dragging and releasing
        if (draggedIndex != -1) {
            furnitures[draggedIndex].item.object.x = mousePos.x - offsetX;
            furnitures[draggedIndex].item.object.y = mousePos.y - offsetY;

            if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
                // Use the object's center point to calculate which grid it should be placed in.
                float centerX = furnitures[draggedIndex].item.object.x + (itemSize / 2.0f);
                float centerY = furnitures[draggedIndex].item.object.y + (itemSize / 2.0f);

                int targetCol = std::floor((centerX - startX) / gridSize);
                int targetRow = std::floor((centerY - startY) / gridSize);

                // Restricted within the boundaries
                targetCol = std::clamp(targetCol, 0, gridCols - 1);
                targetRow = std::clamp(targetRow, 0, gridRows - 1);

                // If the target grid is not occupied, update its logical location.
                if (!IsGridOccupied(targetCol, targetRow, draggedIndex)) {
                    furnitures[draggedIndex].col = targetCol;
                    furnitures[draggedIndex].row = targetRow;
                }

                // Forces entity coordinates to be updated to the latest mesh alignment position (if the target mesh is occupied, it will automatically revert to the original col/row coordinates).
                furnitures[draggedIndex].item.object.x = startX + (furnitures[draggedIndex].col * gridSize) + itemOffset;
                furnitures[draggedIndex].item.object.y = startY + (furnitures[draggedIndex].row * gridSize) + itemOffset;
                
                // Hitbox is updated synchronously to ensure consistent judgment.
                float hitboxPadding = itemSize * 0.1f;
                float hitboxOffset = hitboxPadding / 2.0f;

                furnitures[draggedIndex].item.hitbox.width = itemSize + hitboxPadding;
                furnitures[draggedIndex].item.hitbox.height = itemSize + hitboxPadding;
                furnitures[draggedIndex].item.hitbox.x = furnitures[draggedIndex].item.object.x - hitboxOffset;
                furnitures[draggedIndex].item.hitbox.y = furnitures[draggedIndex].item.object.y - hitboxOffset;

                draggedIndex = -1;
            }
        }
    }


	void render() override
	{
		ClearBackground(DARKGRAY);

        // Draw dynamically scaled grid lines
        float gridTotalWidth = gridCols * gridSize;
        float gridTotalHeight = gridRows * gridSize;
        for (int i = 0; i <= gridCols; i++) {
            float lineX = startX + (i * gridSize);
            DrawLine(lineX, startY, lineX, startY + gridTotalHeight, LIGHTGRAY);
        }
        for (int i = 0; i <= gridRows; i++) {
            float lineY = startY + (i * gridSize);
            DrawLine(startX, lineY, startX + gridTotalWidth, lineY, LIGHTGRAY);
        }

        // Draw all furniture
        for (const auto& f : furnitures) {
            Color boxColor = (f.item.attText == std::string("fire")) ? RED : BLUE;
            DrawRectangleRec(f.item.object, boxColor);
            DrawRectangleLinesEx(f.item.hitbox, 2.0f, WHITE);
            // The text size is also dynamically scaled to prevent the text from overflowing the frame when the view is too small.
            DrawText(f.item.attText, f.item.object.x + 5, f.item.object.y + 5, std::max(10.0f, gridSize * 0.2f), WHITE);
        }

	}
};


//dont worry about this i dont really know what it does exactly but juriel had it in here to manage stuff? or something idk
struct SceneFourFactory : public SceneFactory
{
	std::unique_ptr<Scene> create() override { return std::make_unique<SceneFour>(); }
};
