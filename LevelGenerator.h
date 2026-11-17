#pragma once
#include <string>
#include <vector>
#include "Grid.h" // Includes definitions such as CellType and FengShuiElement.
#include "Furniture.h"

// Preliminary announcement
struct GridCell;

class LevelGenerator {
public:
    // Read the external JSON level file and populate the data into the passed-in grid array and furniture list.
    static bool LoadLevelData(const std::string& filePath,
        std::vector<std::vector<GridCell>>& outGrid,
        std::vector<Furniture*>& outFurnitureList);

private:
    // Helper function: Converts strings or numeric codes in JSON into C++ Enums.
    static CellType MapIntToCellType(int typeCode);
    static FengShuiElement MapStringToElement(const std::string& elementStr);
};