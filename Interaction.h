#pragma once
#include "raylib.h"
#include "Scene.h"
#include "Furniture.h"
#include <cmath> // need std::floor
#include <algorithm> // need std::clamp
#include <vector>


struct GridFurniture {
    Furniture item;
    int col = 0;
    int row = 0;
};

class Interaction {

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

        bool IsGridOccupied(int col, int row, int ignoreIndex = -1);
        void UpdateGridMetrics();


};