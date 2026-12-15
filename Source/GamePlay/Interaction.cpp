#include "Interaction.h"
#include "Feedback.h"


namespace {
    // Returns a color based on the furniture's Feng Shui element.
    Color ElementColor(FengShuiElement element) {
        switch (element) {
        case FengShuiElement::Wood:  return DARKGREEN;
        case FengShuiElement::Fire:  return RED;
        case FengShuiElement::Earth: return PURPLE;
        case FengShuiElement::Metal: return GOLD;
        case FengShuiElement::Water: return BLUE;
        default: return WHITE;
        }
    }
    // Checks if two furniture objects are next to each other on the grid.
    bool IsAdjacent(const GridFurniture& a, const GridFurniture& b) {
        const bool separated = a.col + a.spanCols <= b.col || b.col + b.spanCols <= a.col ||
            a.row + a.spanRows <= b.row || b.row + b.spanRows <= a.row;
        const bool closeX = a.col - 1 <= b.col + b.spanCols - 1 && b.col - 1 <= a.col + a.spanCols - 1;
        const bool closeY = a.row - 1 <= b.row + b.spanRows - 1 && b.row - 1 <= a.row + a.spanRows - 1;
        return separated && closeX && closeY;
    }
}



void Interaction::RecalculateScores(){
    totalScore = 0;
    // Reset the scores for all furniture to zero.
    for (auto& f : furnitures) {
        f.item.points = 0;
    }
    // For each piece of furniture "in the room," find its neighbors by scanning the surrounding area.
    for (int i = 0; i < (int)furnitures.size(); i++) {
        if (!furnitures[i].inRoom) continue;

        auto& f = furnitures[i];
        f.item.points += 50; // Simply placing it in the room grants a base score of 50 (remove if not needed).

        // Keep track of the indices of neighboring cells that have already been counted, to prevent double-counting when a 2x1 piece occupies two cells.
        std::vector<int> countedNeighbors;

        for (int r = f.row - 1; r <= f.row + f.spanRows; r++) {
            for (int c = f.col - 1; c <= f.col + f.spanCols; c++) {
                // Skip squares that extend beyond the room boundaries.
                if (r < 0 || r >= gridRows || c < 0 || c >= gridCols) continue;

                // Skip the squares occupied by furniture and look only at the surrounding ring.
                bool isSelf = (r >= f.row && r < f.row + f.spanRows) &&
                    (c >= f.col && c < f.col + f.spanCols);
                if (isSelf) continue;

                // skip the four diagonal corners
                bool isTopOrBottom = (r == f.row - 1 || r == f.row + f.spanRows);
                bool isLeftOrRight = (c == f.col - 1 || c == f.col + f.spanCols);
                if (isTopOrBottom && isLeftOrRight) continue;

                // Check for other furniture or doors at (c, r) to adjust the score.
                for (int j = 0; j < (int)furnitures.size(); j++) {
                    if (j == i || !furnitures[j].inRoom) continue;

                    const auto& other = furnitures[j];
                    bool hitOther = (c >= other.col && c < other.col + other.spanCols) &&
                        (r >= other.row && r < other.row + other.spanRows);

                    if (hitOther) {
                        // If this neighbor hasn't been calculated yet, call Daniel's scoring function.
                        if (std::find(countedNeighbors.begin(), countedNeighbors.end(), j) == countedNeighbors.end()) {
                            countedNeighbors.push_back(j);

                            int delta = 0;
                            switch (f.item.element) {
                            case FengShuiElement::Fire:  delta = COLLISION::fireUpdate(f.item, other.item);  break;
                            case FengShuiElement::Wood:  delta = COLLISION::woodUpdate(f.item, other.item);  break;
                            case FengShuiElement::Metal: delta = COLLISION::metalUpdate(f.item, other.item); break;
                            case FengShuiElement::Water: delta = COLLISION::waterUpdate(f.item, other.item); break;
                            case FengShuiElement::Earth: delta = COLLISION::earthUpdate(f.item, other.item); break;
                            }
                            f.item.points += delta;
                        }
                    }
                }
            }
        }
        totalScore += f.item.points;
    }
}

Interaction::Interaction(int cols, int rows) : gridCols(cols), gridRows(rows) {InitialGrid(cols, rows);

    woodIcon = LoadTexture("assets/icons/wood.png");
    fireIcon = LoadTexture("assets/icons/fire.png");
    earthIcon = LoadTexture("assets/icons/earth.png");
    metalIcon = LoadTexture("assets/icons/metal.png");
    waterIcon = LoadTexture("assets/icons/water.png");
}
// destructor to unload textures when the Interaction object is destroyed
Interaction::~Interaction() {
    UnloadTexture(woodIcon);
    UnloadTexture(fireIcon);
    UnloadTexture(earthIcon);
    UnloadTexture(metalIcon);
    UnloadTexture(waterIcon);

    for (auto& f : furnitures) {
        if (IsTextureValid(f.texture)) {
            UnloadTexture(f.texture);
        }
    }
}

void Interaction::InitialGrid(int cols, int rows) {
    gridCols = cols;
    gridRows = rows;
    cells.assign(rows, std::vector<GridCell>(cols));

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            cells[r][c].cellType = CellType::None;
        }
    }
}

bool Interaction::IsAreaOccupied(int targetCol, int targetRow, int spanCols, int spanRows, int ignoreIndex){
    for (int i = 0; i < furnitures.size(); i++) {
        if (i == ignoreIndex || !furnitures[i].inRoom) continue;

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

bool Interaction::IsPlacementValid(const GridFurniture& f, int targetCol, int targetRow) {
    for (int row = targetRow; row < targetRow + f.spanRows; row++) {
        for (int column = targetCol; column < targetCol + f.spanCols; column++) {
            if (row < 0 || row >= gridRows || column < 0 || column >= gridCols) {
                return false;
            }
            // Placement is prohibited if any of the occupied spaces is a door.
            if (cells[row][column].cellType == CellType::Door) {
                return false;
            }
        }
    }

    return true;
}

void Interaction::DrawSingleFurniture(const GridFurniture& f){
    /*Color boxColor = GRAY;
    switch (f.item.element) {
    case FengShuiElement::Wood:  boxColor = DARKGREEN; break;
    case FengShuiElement::Fire:  boxColor = RED;       break;
    case FengShuiElement::Earth: boxColor = BROWN;     break;
    case FengShuiElement::Metal: boxColor = GOLD;      break;
    case FengShuiElement::Water: boxColor = BLUE;      break;
    default:                     boxColor = GRAY;      break;
    }*/

    Vector2 origin = { f.item.object.width / 2.0f, f.item.object.height / 2.0f };
    Rectangle renderRec = f.item.object;
    renderRec.x += origin.x;
    renderRec.y += origin.y;

    //drawRectanglePro(renderRec, origin, f.item.rotationAngle, boxColor);
    /*DrawRectangleLinesEx(f.item.hitbox, 2.0f, WHITE);*/
    /*DrawText(f.name.c_str(), f.item.object.x + 5, f.item.object.y + 5, std::max(10.0f, gridPixel * 0.2f), WHITE);*/

	//draw the texture of the furniture
    DrawTexturePro(f.texture, { 0, 0, (float)f.texture.width, (float)f.texture.height }, renderRec, origin, f.item.rotationAngle, WHITE);

    Texture2D icon{};

    switch (f.item.element) {
    case FengShuiElement::Wood:  icon = woodIcon; break;
    case FengShuiElement::Fire:  icon = fireIcon; break;
    case FengShuiElement::Earth: icon = earthIcon; break;
    case FengShuiElement::Metal: icon = metalIcon; break;
    case FengShuiElement::Water: icon = waterIcon; break;
    default: break;
    }

    // Draw Feng Shui element icon
    if (IsTextureValid(icon) /*&& !(draggedIndex != -1 && &f == &furnitures[draggedIndex])*/) {

        float iconSize = 25.0f;
        float gap = -11.0f;

        Vector2 gridCenter = {startX + (f.col + f.spanCols / 2.0f) * gridPixel, startY + (f.row + f.spanRows / 2.0f) * gridPixel};
        Vector2 iconOffset = { (f.spanCols * gridPixel) / 2.0f + iconSize / 2.0f + gap,-((f.spanRows * gridPixel) / 2.0f + iconSize / 2.0f + gap) };
        float angle = f.item.rotationAngle * DEG2RAD;
        Vector2 rotatedOffset = { iconOffset.x * cosf(angle) - iconOffset.y * sinf(angle), iconOffset.x * sinf(angle) + iconOffset.y * cosf(angle) };
        Vector2 iconPosition = { gridCenter.x + rotatedOffset.x, gridCenter.y + rotatedOffset.y };
        Rectangle iconRec = { iconPosition.x, iconPosition.y, iconSize, iconSize };

       // Make the icon visible while dragging, keeping it aligned with the furniture
        if (draggedIndex >= 0 && &f == &furnitures[draggedIndex]) {gridCenter = {startX + ((f.item.object.x - startX) / gridPixel + f.spanCols / 2.0f) * gridPixel,startY + ((f.item.object.y - startY) / gridPixel + f.spanRows / 2.0f) * gridPixel};        
        
        DrawTexturePro(icon,{ 0, 0, (float)icon.width, (float)icon.height },iconRec,{ iconSize / 2.0f, iconSize / 2.0f }, f.item.rotationAngle, WHITE);
    }
   


}
void Interaction::DrawDraggedFurniture() {
    if (draggedIndex != -1 && furnitures[draggedIndex].inRoom) {
        DrawSingleFurniture(furnitures[draggedIndex]);
    }
}

void Interaction::HandleInput(Vector2 mousePos){
    float itemSize = gridPixel * 0.95f;
    float itemOffset = (gridPixel - itemSize) / 2.0f;

    // Drag detection
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        for (int i = furnitures.size() - 1; i >= 0; i--) {
            if (!furnitures[i].inRoom) continue;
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
        float hitboxPadding = itemSize * 0.1f;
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

        if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
            // Get the mesh size of the current object
            int sCols = furnitures[draggedIndex].spanCols;
            int sRows = furnitures[draggedIndex].spanRows;

            // Calculate which grid it should be placed in.
            int targetCol = (int)std::round((furnitures[draggedIndex].item.object.x - itemOffset - startX) / gridPixel);
            int targetRow = (int)std::round((furnitures[draggedIndex].item.object.y - itemOffset - startY) / gridPixel);

            // Restricted within the boundaries
            targetCol = std::clamp(targetCol, 0, gridCols - sCols);
            targetRow = std::clamp(targetRow, 0, gridRows - sRows);

            // If the target grid is not occupied and placement is valid, update its logical location.
            const bool validPlacement = !IsAreaOccupied(targetCol, targetRow, sCols, sRows, draggedIndex) &&
                IsPlacementValid(furnitures[draggedIndex], targetCol, targetRow);
            if (validPlacement) {
                furnitures[draggedIndex].col = targetCol;
                furnitures[draggedIndex].row = targetRow;
                draggedFromInventory = false;
            }
            else if (draggedFromInventory) { // If an item is pulled out of a storage box but placed in an invalid location (overlapping with something else or blocking a door), it is immediately returned to the storage box.
                furnitures[draggedIndex].inRoom = false;
                draggedFromInventory = false;
                draggedIndex = -1;
                return;
            }
            // Forces entity coordinates to be updated to the latest mesh alignment position (if the target mesh is occupied, it will automatically revert to the original col/row coordinates).
            auto& f = furnitures[draggedIndex];
            f.item.object.x = startX + (f.col * gridPixel) + itemOffset;
            f.item.object.y = startY + (f.row * gridPixel) + itemOffset;
            // Hitbox is updated synchronously to ensure consistent judgment.
            float hitboxPadding = itemSize * 0.1f;
            float hitboxOffset = hitboxPadding / 2.0f;

            f.item.hitbox.width = f.item.object.width + hitboxPadding;
            f.item.hitbox.height = f.item.object.height + hitboxPadding;
            f.item.hitbox.x = f.item.object.x - hitboxOffset;
            f.item.hitbox.y = f.item.object.y - hitboxOffset;

            // Calculates the center position of the furniture object for displaying feedback.
            feedbackPosition = {
                f.item.object.x + f.item.object.width / 2.0f,
                f.item.object.y + f.item.object.height / 2.0f
            };
            // Stores the feedback type based on whether the furniture placement is valid.
            // Also stores the Feng Shui element of the furniture.
            feedbackEvent = { validPlacement ? PlacementFeedback::Positive : PlacementFeedback::Negative, f.item.element };
            if (validPlacement) {
                for (int i = 0; i < (int)furnitures.size(); ++i) {
                    if (i == draggedIndex || !IsAdjacent(f, furnitures[i])) continue;
                    // Checks the relationship points between both furniture objects.
                    // If either relationship gives negative points, the placement receives negative feedback.
                    if (COLLISION::relationshipPoints(f.item, furnitures[i].item) < 0 ||
                        COLLISION::relationshipPoints(furnitures[i].item, f.item) < 0) {
                        feedbackEvent.type = PlacementFeedback::Negative;
                        break;
                    }
                }
            }
            // Sets how long the feedback should remain visible 
            feedbackTimer = 0.55f;
            feedbackPending = true;

            RecalculateScores();
            draggedIndex = -1;
        }
    }

}

void Interaction::DrawGrid(){

    feedbackTimer = std::max(0.0f, feedbackTimer - GetFrameTime());
    if (feedbackTimer > 0.0f) {
        // Calculates the strength of the feedback based on the remaining time.
        // The value gets smaller as the timer runs out.
        const float strength = feedbackTimer / 0.55f;
        // Checks if the furniture placement received positive feedback.
        if (feedbackEvent.type == PlacementFeedback::Positive) {
            // Creates a transparent glow using the furniture's Feng Shui element color.
            const Color glow = Fade(ElementColor(feedbackEvent.element), 0.28f * strength);
            // Draws a filled circle around the furniture to show positive feedback.
            DrawCircleV(feedbackPosition, gridPixel * (0.7f + strength * 0.35f), glow);
            // Draws an outline around the furniture that fades as the timer decreases.
            DrawCircleLines(
                (int)feedbackPosition.x,
                (int)feedbackPosition.y,
                gridPixel * 0.55f,
                Fade(ElementColor(feedbackEvent.element), strength)
            );
            // Checks if the furniture placement received negative feedback.
        }
        else if (feedbackEvent.type == PlacementFeedback::Negative) {
            // Draws a dark transparent circle to show negative feedback.
            DrawCircleV(feedbackPosition, gridPixel * 0.75f, Fade(DARKGRAY, 0.36f * strength));
            // Creates a shaking effect by using a sine wave.
            const float shake = std::sin(GetTime() * 45.0f) * gridPixel * 0.12f * strength;
            // Draws a horizontal red line that moves slightly to create a shaking effect.
            DrawLineEx(
                { feedbackPosition.x - gridPixel * 0.35f + shake, feedbackPosition.y },
                { feedbackPosition.x + gridPixel * 0.35f + shake, feedbackPosition.y },
                3.0f,
                Fade(RED, strength)
            );
            // Draws a vertical red line to complete the X-shaped negative feedback symbol.
            DrawLineEx(
                { feedbackPosition.x, feedbackPosition.y - gridPixel * 0.35f },
                { feedbackPosition.x, feedbackPosition.y + gridPixel * 0.35f },
                3.0f,
                Fade(RED, strength)
            );
        }
    }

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

    for (int r = 0; r < (int)cells.size(); r++) {
        for (int c = 0; c < (int)cells[r].size(); c++) {
            if (cells[r][c].cellType == CellType::Door) {
                Rectangle cellRec = {
                    startX + c * gridPixel,
                    startY + r * gridPixel,
                    gridPixel,
                    gridPixel
                };
                DrawRectangleRec(cellRec, Fade(RED, 0.35f));
            }
        }
    }

    // Draw all furniture and text (except the dragged one)
    for (int i = 0; i < (int)furnitures.size(); i++) {
            if (!furnitures[i].inRoom || i == draggedIndex) continue;
            DrawSingleFurniture(furnitures[i]);
    }

    //Check for collisions with all other objects on the field that are not being dragged.(Develop visually debugged text)
    if (draggedIndex != -1) {
        for (int i = 0; i < (int)furnitures.size(); i++) {
             if (i != draggedIndex && furnitures[i].inRoom) {
                    COLLISION::info(furnitures[draggedIndex].item, furnitures[i].item, screenUpperLimit);
             }
        }
    }
    
}

PlacementFeedbackEvent Interaction::TakeFeedback() {
    if (!feedbackPending) return {};
    feedbackPending = false;
    return feedbackEvent;
}
