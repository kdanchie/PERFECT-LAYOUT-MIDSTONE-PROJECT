#pragma once
#include "FengShuiTypes.h"
class Furniture;

struct GridCell {
    int gridCol;
    int gridRow;

    // Grid's built-in properties
    FengShuiElement terrainElement; // The Five Elements of the Grid Itself
    CellType cellType = CellType::None;

    // Occupied status
    bool isOccupied;
    Furniture* occupiedFurniture;   // Points to the furniture placed in this slot; nullptr if no such furniture exists.
};