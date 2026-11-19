#include "Interaction.h"

Interaction::Interaction(int cols, int rows) : gridCols(cols), gridRows(rows) {}

bool Interaction::IsAreaOccupied(int targetCol, int targetRow, int spanCols, int spanRows, int ignoreIndex){
    for (int i = 0; i < furnitures.size(); i++) {
        if (i == ignoreIndex) continue;

        int fCol = furnitures[i].col;
        int fRow = furnitures[i].row;
        int fSpanCols = furnitures[i].spanCols;
        int fSpanRows = furnitures[i].spanRows;

        // Check if the grid ranges of the two objects overlap on both the X and Y axes.
        bool overlapX = (targetCol < fCol + fSpanCols) && (targetCol + spanCols > fCol);
        bool overlapY = (targetRow < fRow + fSpanRows) && (targetRow + spanRows > fRow);

        if (overlapX && overlapY) {
            return true;
        }
    }
    return false;
}

void Interaction::UpdateGridMetrics(){
    // Make the grid occupy 80% of the shortest side of the viewport to achieve dynamic scaling.
    float minScreenSize = std::min(GetScreenWidth(), GetScreenHeight());
    gridPixel = (minScreenSize * 0.8f) / std::max(gridCols, gridRows);

    float gridTotalWidth = gridCols * gridPixel;
    float gridTotalHeight = gridRows * gridPixel;
    startX = (GetScreenWidth() - gridTotalWidth) / 2.0f;
    startY = (GetScreenHeight() - gridTotalHeight) / 2.0f;
}

void Interaction::HandleInput(Vector2 mousePos){
    float itemSize = gridPixel * 0.8f;
    float itemOffset = (gridPixel - itemSize) / 2.0f;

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
        //Update furniture coordinates
        furnitures[draggedIndex].item.object.x = mousePos.x - offsetX;
        furnitures[draggedIndex].item.object.y = mousePos.y - offsetY;

        //Update Hitbox coordinates, make collision detection able to catch
        float itemSize = gridPixel * 0.8f;
        float hitboxPadding = itemSize * 0.25f;
        float hitboxOffset = hitboxPadding / 2.0f;
        furnitures[draggedIndex].item.hitbox.x = furnitures[draggedIndex].item.object.x - hitboxOffset;
        furnitures[draggedIndex].item.hitbox.y = furnitures[draggedIndex].item.object.y - hitboxOffset;

        // Rotate clockwise
        if (IsKeyPressed(KEY_P)) {
            furnitures[draggedIndex].item.rotationAngle += 45;
            if (furnitures[draggedIndex].item.rotationAngle >= 360)
                furnitures[draggedIndex].item.rotationAngle = 0;
        }
        // Rotate counterclockwise
        if (IsKeyPressed(KEY_O)) {
            furnitures[draggedIndex].item.rotationAngle -= 45;
            if (furnitures[draggedIndex].item.rotationAngle < 0)
                furnitures[draggedIndex].item.rotationAngle = 315;
        }

        //The dragged object cannot extend beyond the top edge of the screen.
        /*furnitures[draggedIndex].item.ScreenLimit(screenUpperLimit);*/
          
        if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
            // Get the mesh size of the current object
            int sCols = furnitures[draggedIndex].spanCols;
            int sRows = furnitures[draggedIndex].spanRows;

            // Use the object's center point to calculate which grid it should be placed in.
            float centerX = furnitures[draggedIndex].item.object.x + (furnitures[draggedIndex].item.object.width / 2.0f);
            float centerY = furnitures[draggedIndex].item.object.y + (furnitures[draggedIndex].item.object.height / 2.0f);

            int targetCol = std::floor((centerX - startX) / gridPixel);
            int targetRow = std::floor((centerY - startY) / gridPixel);

            // Restricted within the boundaries
            targetCol = std::clamp(targetCol, 0, gridCols - sCols);
            targetRow = std::clamp(targetRow, 0, gridRows - sRows);

            // If the target grid is not occupied, update its logical location.
            if (!IsAreaOccupied(targetCol, targetRow, sCols, sRows, draggedIndex)) {
                furnitures[draggedIndex].col = targetCol;
                furnitures[draggedIndex].row = targetRow;
            }

            // Forces entity coordinates to be updated to the latest mesh alignment position (if the target mesh is occupied, it will automatically revert to the original col/row coordinates).
            furnitures[draggedIndex].item.object.x = startX + (furnitures[draggedIndex].col * gridPixel) + itemOffset;
            furnitures[draggedIndex].item.object.y = startY + (furnitures[draggedIndex].row * gridPixel) + itemOffset;
            // Hitbox is updated synchronously to ensure consistent judgment.
            float actualWidth = (sCols * gridPixel) - (itemOffset * 2.0f);
            float actualHeight = (sRows * gridPixel) - (itemOffset * 2.0f);
            float hitboxPadding = gridPixel * 0.8f * 0.25f;
            float hitboxOffset = hitboxPadding / 2.0f;

            furnitures[draggedIndex].item.hitbox.width = actualWidth + hitboxPadding;
            furnitures[draggedIndex].item.hitbox.height = actualHeight + hitboxPadding;
            furnitures[draggedIndex].item.hitbox.x = furnitures[draggedIndex].item.object.x - hitboxOffset;
            furnitures[draggedIndex].item.hitbox.y = furnitures[draggedIndex].item.object.y - hitboxOffset;

            draggedIndex = -1;
        }
    }

}

void Interaction::DrawGrid(){
    // Draw dynamically scaled grid lines
    float gridTotalWidth = gridCols * gridPixel;
    float gridTotalHeight = gridRows * gridPixel;
    for (int i = 0; i <= gridCols; i++) {
        float lineX = startX + (i * gridPixel);
        DrawLine(lineX, startY, lineX, startY + gridTotalHeight, LIGHTGRAY);
    }
    for (int i = 0; i <= gridRows; i++) {
        float lineY = startY + (i * gridPixel);
        DrawLine(startX, lineY, startX + gridTotalWidth, lineY, LIGHTGRAY);
    }

    // Draw all furniture and text
    for (const auto& f : furnitures) {
        Color boxColor = (f.item.GetAttributeName(f.item.attribute).data()) ? RED : BLUE;
        Vector2 origin = { f.item.object.width / 2.0f, f.item.object.height / 2.0f };

        Rectangle renderRec = f.item.object;
        renderRec.x += origin.x;
        renderRec.y += origin.y;
        DrawRectanglePro(renderRec, origin, f.item.rotationAngle, boxColor);

        DrawRectangleLinesEx(f.item.hitbox, 2.0f, WHITE);
        DrawText(f.item.GetAttributeName(f.item.attribute).data(), f.item.object.x + 5, f.item.object.y + 5, std::max(10.0f, gridPixel * 0.2f), WHITE);

        //Check for collisions with all other objects on the field that are not being dragged.(Develop visually debugged text)
        if (draggedIndex != -1) {
            for (int i = 0; i < furnitures.size(); i++) {
                if (i != draggedIndex) {
                    COLLISION::info(furnitures[draggedIndex].item, furnitures[i].item, screenUpperLimit);
                }
            }
        }
    }
}

void Interaction::RefreshScreenLayout() {
    // The grid is only recalculated when the viewport is resized by the player.
    UpdateGridMetrics();

    // Based on the new grid size, reposition the pixel coordinates of all furniture and the Hitbox size at once.
    float itemOffset = (gridPixel - (gridPixel * 0.8f)) / 2.0f;
    for (int i = 0; i < furnitures.size(); i++) {
        int sCols = furnitures[i].spanCols;
        int sRows = furnitures[i].spanRows;

        furnitures[i].item.object.x = startX + (furnitures[i].col * gridPixel) + itemOffset;
        furnitures[i].item.object.y = startY + (furnitures[i].row * gridPixel) + itemOffset;
        // Width and height need to be calculated based on the number of grid cells occupied, and the margins should be deducted.
        furnitures[i].item.object.width = (sCols * gridPixel) - (itemOffset * 2.0f);
        furnitures[i].item.object.height = (sRows * gridPixel) - (itemOffset * 2.0f);

        // Hitbox updates simultaneously
        float hitboxPadding = gridPixel * 0.8f * 0.1f;
        float hitboxOffset = hitboxPadding / 2.0f;

        furnitures[i].item.hitbox.width = furnitures[i].item.object.width + hitboxPadding;
        furnitures[i].item.hitbox.height = furnitures[i].item.object.height + hitboxPadding;
        furnitures[i].item.hitbox.x = furnitures[i].item.object.x - hitboxOffset;
        furnitures[i].item.hitbox.y = furnitures[i].item.object.y - hitboxOffset;
    }
    
}
