
#pragma once
#include "Scene.h"
#include "Furniture.h"
#include "Collision.h"
#include "Timer.h"

class SceneOne : public Scene{


public:
	enum class LevelState { Playing, Success, GameOver };
	Rectangle boxA, boxB, hitboxB;
	int screenUpperLimit = 40;
	bool collision = false;
	Furniture newBox = Furniture(FengShuiElement::Water, Category::Electric, GetScreenWidth() / 2.0f - 30, GetScreenHeight() / 2.0f - 30, 60, 60);
	Furniture staticBox = Furniture(FengShuiElement::Water, Category::Plant, GetScreenWidth() / 2.0f - 30, GetScreenHeight() / 2.0f - 30, 60, 60);
	Furniture* selectedFurniture = nullptr;
	Furniture* draggedFurniture = nullptr;
	Vector2 dragOffset = { 0.0f, 0.0f };
	Rectangle placementArea = { 20, 50, 530, 380 };
	Rectangle inventoryPanel = { 570, 50, 220, 125 };
	Rectangle newBoxInventoryItem = { 580, 80, 200, 40 };
	Rectangle staticBoxInventoryItem = { 580, 125, 200, 40 };
	bool newBoxInRoom = false;
	bool staticBoxInRoom = false;
	LevelState levelState = LevelState::Playing;
	Rectangle restartButton = { 280, 300, 240, 50 };

	SceneOne() {
		boxA = { 10, GetScreenHeight() / 2.0f - 50, 200, 100 };
		boxB = { GetScreenWidth() / 2.0f - 30, GetScreenHeight() / 2.0f - 30, 60, 60 };
		hitboxB = { GetScreenWidth() / 2.0f - 30, GetScreenHeight() / 2.0f - 30, boxB.width + 15, boxB.height + 15 };
	};
	~SceneOne() = default;

	std::string_view get_name() const override { return "Scene One"; }
	// Places furniture in the center of the placement area.
	void PlaceFurniture(Furniture& furniture) {
		furniture.object.x = placementArea.x + (placementArea.width - furniture.object.width) / 2.0f;
		furniture.object.y = placementArea.y + (placementArea.height - furniture.object.height) / 2.0f;
		furniture.hitbox.x = furniture.object.x - (furniture.object.width / 12);
		furniture.hitbox.y = furniture.object.y - (furniture.object.height / 12);
	}
	// Makes sure furniture cannot move outside the placement area.
	void KeepFurnitureInsideArea(Furniture& furniture) {
		if (furniture.object.x < placementArea.x) {
			furniture.object.x = placementArea.x;
		}
		if (furniture.object.y < placementArea.y) {
			furniture.object.y = placementArea.y;
		}
		if (furniture.object.x + furniture.object.width > placementArea.x + placementArea.width) {
			furniture.object.x = placementArea.x + placementArea.width - furniture.object.width;
		}
		if (furniture.object.y + furniture.object.height > placementArea.y + placementArea.height) {
			furniture.object.y = placementArea.y + placementArea.height - furniture.object.height;
		}

		furniture.hitbox.x = furniture.object.x - (furniture.object.width / 12);
		furniture.hitbox.y = furniture.object.y - (furniture.object.height / 12);
	}

	void ResetLevel() {
		newBoxInRoom = false;
		staticBoxInRoom = false;
		selectedFurniture = nullptr;
		draggedFurniture = nullptr;
		newBox.rotation = 0.0f;
		staticBox.rotation = 0.0f;
		levelTimer.Reset();
		levelState = LevelState::Playing;
	}

	void resize(int width, int height) override {}
	void update(float time, float dt) override {
		Vector2 mousePosition = GetMousePosition();

		// Check if the game is not currently playing and if the left mouse button was pressed while the mouse is over the restart button.
		if (levelState != LevelState::Playing) {
			if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(mousePosition, restartButton)) {
				ResetLevel();
			}
			return;
		}

		levelTimer.Update(dt);
		// Check if the timer has reached zero, also prevents timer from going negative zero and sets the level state to GameOver, also clears the selected and dragged furniture pointers.
		if (levelTimer.IsFinished()) {
			levelState = LevelState::GameOver;
			selectedFurniture = nullptr;
			draggedFurniture = nullptr;
			return;
		}

		bool inventoryItemClicked = false;
		 
		// Check if the left mouse button was just pressed.
		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
			if (CheckCollisionPointRec(mousePosition, newBoxInventoryItem)) {
				if (!newBoxInRoom) {
					PlaceFurniture(newBox);
					newBoxInRoom = true;
				}
				selectedFurniture = &newBox;
				draggedFurniture = nullptr;
				inventoryItemClicked = true;
			}
			else if (CheckCollisionPointRec(mousePosition, staticBoxInventoryItem)) {
				if (!staticBoxInRoom) {                                                                         // Only places the furniture if it has not been placed yet.
					PlaceFurniture(staticBox);                                                                  // Moves the gold furniture to the center of the placement area.
					staticBoxInRoom = true;                                                                     // Marks the gold furniture as placed.
				}
				selectedFurniture = &staticBox;
				draggedFurniture = nullptr;
				// Records that an inventory item was clicked.
				inventoryItemClicked = true;                                                                        
			}

			// Checks if the mouse clicked on the gold furniture in the room.
			if (!inventoryItemClicked && staticBoxInRoom && CheckCollisionPointRec(mousePosition, staticBox.object)) {
				// Select the static box to drag.
				selectedFurniture = &staticBox;
				draggedFurniture = &staticBox;
			}
			  // If the gold furniture was not clicked, check the blue furniture.
			else if (!inventoryItemClicked && newBoxInRoom && CheckCollisionPointRec(mousePosition, newBox.object)) {
				selectedFurniture = &newBox;
				draggedFurniture = &newBox;
			}
			else if (!inventoryItemClicked) {                                                                    // If nothing was clicked, clear the current selection.
				selectedFurniture = nullptr;
				draggedFurniture = nullptr;
			}

			// Check if a furniture object was selected.
			if (draggedFurniture != nullptr) {

				// This prevents the object from snapping directly to the mouse cursor.
				dragOffset = {
					mousePosition.x - draggedFurniture->object.x,
					mousePosition.y - draggedFurniture->object.y
				};
			}

		}

		if (selectedFurniture != nullptr && IsKeyPressed(KEY_R)) {
			selectedFurniture->rotation -= 45.0f;
		}
		
		// Check if furniture is selected and the left mouse button is being held.
		if (draggedFurniture != nullptr && IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
			draggedFurniture->object.x = mousePosition.x - dragOffset.x;
			draggedFurniture->object.y = mousePosition.y - dragOffset.y;
		}

		// Check if the left mouse button was released.
		if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
			// Stop dragging
			draggedFurniture = nullptr;
		}

		if (newBoxInRoom) {
			KeepFurnitureInsideArea(newBox);
		}
		if (staticBoxInRoom) {
			KeepFurnitureInsideArea(staticBox);
		}

		if (newBoxInRoom && staticBoxInRoom) {
			if (COLLISION::detection(newBox, staticBox)) {
				levelState = LevelState::Success;
				selectedFurniture = nullptr;
				draggedFurniture = nullptr;
				return;
			}
			COLLISION::info(newBox, staticBox, screenUpperLimit);
		}
		
	}
	void render() override
	{
		ClearBackground(RAYWHITE);

		DrawText(TextFormat("Time remaining: %03.0f", levelTimer.GetRemainingTime()), 10, 10, 20, BLACK);
		DrawText("Welcome to Perfect Layout!", 200, 200, 20, LIGHTGRAY);
		// Draws the inventory panel background.
		DrawRectangleRec(placementArea, Fade(LIGHTGRAY, 0.35f));
		// Draws the inventory panel outline.
		DrawRectangleLinesEx(placementArea, 3, DARKGRAY);
		DrawText("Furniture must stay inside this area", 35, 58, 16, DARKGRAY);

		DrawRectangleRec(inventoryPanel, Fade(LIGHTGRAY, 0.9f));
		DrawRectangleLinesEx(inventoryPanel, 2, DARKGRAY);
		DrawText("Furniture inventory", 580, 58, 18, BLACK);
		// Draws the blue furniture inventory button.
	   // Changes to blue when the furniture is selected.
		DrawRectangleRec(newBoxInventoryItem, selectedFurniture == &newBox ? SKYBLUE : RAYWHITE);
		DrawRectangleLinesEx(newBoxInventoryItem, 1, DARKBLUE);
		DrawText(TextFormat("Blue furniture: %s", newBoxInRoom ? "Placed (unavailable)" : "Available"), 588, 91, 16, BLACK);

		DrawRectangleRec(staticBoxInventoryItem, selectedFurniture == &staticBox ? SKYBLUE : RAYWHITE);
		DrawRectangleLinesEx(staticBoxInventoryItem, 1, DARKBLUE);
		DrawText(TextFormat("Gold furniture: %s", staticBoxInRoom ? "Placed (unavailable)" : "Available"), 588, 136, 16, BLACK);
		if (staticBoxInRoom) {
			DrawRectanglePro(staticBox.object,
				{ staticBox.object.width / 2.0f, staticBox.object.height / 2.0f },
				staticBox.rotation, GOLD);
			DrawRectangleLinesEx(staticBox.hitbox, 1, GOLD);
		}

		if (newBoxInRoom) {
			DrawRectanglePro(newBox.object,
				{ newBox.object.width / 2.0f, newBox.object.height / 2.0f },
				newBox.rotation, BLUE);
			DrawRectangleLinesEx(newBox.hitbox, 1, BLUE);
		}

		if (levelState != LevelState::Playing) {
			DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.65f));

			if (levelState == LevelState::Success) {
				DrawText("LEVEL COMPLETE!", 250, 170, 30, GREEN);
				DrawText("Press 2 to advance to the next level", 205, 220, 20, WHITE);
			}
			else {
				DrawText("GAME OVER", 300, 170, 30, RED);
				DrawText("Time ran out before the furniture collided", 200, 220, 20, WHITE);
			}

			DrawRectangleRec(restartButton, RAYWHITE);
			DrawRectangleLinesEx(restartButton, 2, DARKGRAY);
			DrawText("Restart level", 330, 315, 20, BLACK);
		}

		//if (collision)
		//{

		//	// Draw collision message
		//	DrawText("COLLISION!", GetScreenWidth() / 2 - MeasureText("COLLISION!", 20) / 2, screenUpperLimit / 2 - 10, 20, BLACK);
		//}
	}

private:
	Timer levelTimer{ 20.0f };
};

struct SceneOneFactory : public SceneFactory
{
	std::unique_ptr<Scene> create() override { return std::make_unique<SceneOne>(); }

};
