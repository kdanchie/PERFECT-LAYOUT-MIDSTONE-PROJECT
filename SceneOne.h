#pragma once
#include "Scene.h"
#include "Furniture.h"
#include "Collision.h"

class SceneOne : public Scene{


public:
	Rectangle boxA, boxB, hitboxB;
	int screenUpperLimit = 40;
	bool collision = false;
	Furniture newBox = Furniture(1, 1, GetScreenWidth() / 2.0f - 30, GetScreenHeight() / 2.0f - 30, 60, 60);
	Furniture staticBox = Furniture(2, 1, GetScreenWidth() / 2.0f - 30, GetScreenHeight() / 2.0f - 30, 60, 60);
	Furniture* selectedFurniture = nullptr;
	Furniture* draggedFurniture = nullptr;
	Vector2 dragOffset = { 0.0f, 0.0f };
	Rectangle placementArea = { 20, 50, 530, 380 };
	Rectangle inventoryPanel = { 570, 50, 220, 125 };
	Rectangle newBoxInventoryItem = { 580, 80, 200, 40 };
	Rectangle staticBoxInventoryItem = { 580, 125, 200, 40 };
	bool newBoxInRoom = false;
	bool staticBoxInRoom = false;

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

	void resize(int width, int height) override {}
	void update(float time, float dt) override {
		Vector2 mousePosition = GetMousePosition();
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
				if (!staticBoxInRoom) {
					PlaceFurniture(staticBox);
					staticBoxInRoom = true;
				}
				selectedFurniture = &staticBox;
				draggedFurniture = nullptr;
				inventoryItemClicked = true;
			}

			// Check if the mouse is inside a furniture object.
			if (!inventoryItemClicked && staticBoxInRoom && CheckCollisionPointRec(mousePosition, staticBox.object)) {
				// Select the static box to drag.
				selectedFurniture = &staticBox;
				draggedFurniture = &staticBox;
			}
			// If the mouse is not inside the static box, check the new box.
			else if (!inventoryItemClicked && newBoxInRoom && CheckCollisionPointRec(mousePosition, newBox.object)) {
				selectedFurniture = &newBox;
				draggedFurniture = &newBox;
			}
			else if (!inventoryItemClicked) {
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
			COLLISION::info(newBox, staticBox, screenUpperLimit);
		}
		
	}
	void render() override
	{
		ClearBackground(RAYWHITE);

		DrawText("Welcome to Perfect Layout!", 200, 200, 20, LIGHTGRAY);
		DrawRectangleRec(placementArea, Fade(LIGHTGRAY, 0.35f));
		DrawRectangleLinesEx(placementArea, 3, DARKGRAY);
		DrawText("Furniture must stay inside this area", 35, 58, 16, DARKGRAY);

		DrawRectangleRec(inventoryPanel, Fade(LIGHTGRAY, 0.9f));
		DrawRectangleLinesEx(inventoryPanel, 2, DARKGRAY);
		DrawText("Furniture inventory", 580, 58, 18, BLACK);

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

		//if (collision)
		//{

		//	// Draw collision message
		//	DrawText("COLLISION!", GetScreenWidth() / 2 - MeasureText("COLLISION!", 20) / 2, screenUpperLimit / 2 - 10, 20, BLACK);
		//}
	}
};

struct SceneOneFactory : public SceneFactory
{
	std::unique_ptr<Scene> create() override { return std::make_unique<SceneOne>(); }

};

