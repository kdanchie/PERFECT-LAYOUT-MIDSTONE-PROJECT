#include "Interaction.h"

bool Interaction::IsGridOccupied(int col, int row, int ignoreIndex){
    for (int i = 0; i < furnitures.size(); i++) {
        if (i == ignoreIndex) continue;
        if (furnitures[i].col == col && furnitures[i].row == row) {
            return true;
        }
    }
    return false;
}

void Interaction::UpdateGridMetrics(){
    // Make the grid occupy 80% of the shortest side of the viewport to achieve dynamic scaling.
    float minScreenSize = std::min(GetScreenWidth(), GetScreenHeight());
    gridSize = (minScreenSize * 0.8f) / std::max(gridCols, gridRows);

    float gridTotalWidth = gridCols * gridSize;
    float gridTotalHeight = gridRows * gridSize;
    startX = (GetScreenWidth() - gridTotalWidth) / 2.0f;
    startY = (GetScreenHeight() - gridTotalHeight) / 2.0f;
}
