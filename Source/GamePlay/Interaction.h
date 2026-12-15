#pragma once
#include "raylib.h"
#include "Furniture.h"
#include "Collision.h"
#include "Grid.h"
#include <string>
#include <cmath> // need std::floor
#include <algorithm> // need std::clamp and std::find
#include <vector>

// Used to remember which "cell" the furniture was placed in.
struct GridFurniture {
    std::string name = "Furniture";
    Furniture item;
    int col = 0;
    int row = 0;
    int spanCols = 1;
    int spanRows = 1;
    bool inRoom = false; // false = Still in the storage box; true = Already moved into the room
	Texture2D texture{};

};

// Defines the different types of feedback that can happen when placing furniture.
enum class PlacementFeedback { None, Positive, Negative };
// Stores information about a furniture placement feedback event.
struct PlacementFeedbackEvent {
    PlacementFeedback type = PlacementFeedback::None;
    FengShuiElement element = FengShuiElement::None;
};

class Interaction {
public: 
    int screenUpperLimit = 40;

    int totalScore = 0;
    void RecalculateScores();

    std::vector<GridFurniture> furnitures;  // An array storing all furniture on a grid
    int draggedIndex = -1;                  // Record the index of the furniture currently being dragged (-1 means none).
    bool draggedFromInventory = false;      // Record whether it was dragged out of the storage box.
    float offsetX = 0.0f;
    float offsetY = 0.0f;

    std::vector<std::vector<GridCell>> cells;

    // Grid size setting (can be changed according to level)
    int gridCols;       // X-axis number of divisions
    int gridRows;       // Y-axis number of divisions
    Interaction(int cols, int rows);

    // These variables are calculated dynamically for each frame and are no longer given fixed absolute values.
    float gridPixel = 0.0f;
    float startX = 0.0f;
    float startY = 0.0f;

    // Stores the current furniture placement feedback information.
    PlacementFeedbackEvent feedbackEvent{};
    Vector2 feedbackPosition{};
    float feedbackTimer = 0.0f;
    bool feedbackPending = false;

    bool IsAreaOccupied(int targetCol, int targetRow, int spanCols, int spanRows, int ignoreIndex = -1);

    //Icon textures for Feng Shui elements
    Texture2D woodIcon{};
    Texture2D fireIcon{};
    Texture2D earthIcon{};
    Texture2D metalIcon{};
    Texture2D waterIcon{};
    ~Interaction();

private:
    void DrawSingleFurniture(const GridFurniture& f);

public:
    void InitialGrid(int cols, int rows);
    bool IsPlacementValid(const GridFurniture& f, int targetCol, int targetRow);
    void HandleInput(Vector2 mousePos); // Handling mouse clicks, drags, releases, and grid alignment.
    void DrawGrid();                         // The logic for handling all line drawing and furniture drawing
    void DrawDraggedFurniture();
    PlacementFeedbackEvent TakeFeedback();

};
