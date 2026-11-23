#if 0
#pragma once
#include "Scene.h"
#include "Furniture.h"
#include "Collision.h"

class SceneOne : public Scene{


public:
	Rectangle boxA, boxB, hitboxB;
	int screenUpperLimit = 40;
	bool collision = false;
	Furniture newBox = Furniture(Attribute::Water, Category::Electric, GetScreenWidth() / 2.0f - 30, GetScreenHeight() / 2.0f - 30, 60, 60);
	Furniture staticBox = Furniture(Attribute::Water, Category::Plant, GetScreenWidth() / 2.0f - 30, GetScreenHeight() / 2.0f - 30, 60, 60);
	Furniture* selectedFurniture = nullptr;
	Furniture* draggedFurniture = nullptr;
	Vector2 dragOffset = { 0.0f, 0.0f };

	SceneOne() {
		boxA = { 10, GetScreenHeight() / 2.0f - 50, 200, 100 };
		boxB = { GetScreenWidth() / 2.0f - 30, GetScreenHeight() / 2.0f - 30, 60, 60 };
		hitboxB = { GetScreenWidth() / 2.0f - 30, GetScreenHeight() / 2.0f - 30, boxB.width + 15, boxB.height + 15 };
	};
	~SceneOne() = default;

	std::string_view get_name() const override { return "Scene One"; }

	void resize(int width, int height) override {}
	void update(float time, float dt) override {
		Vector2 mousePosition = GetMousePosition();
		 
		// Check if the left mouse button was just pressed.
		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {

			// Check if the mouse is inside the static box.
			if (CheckCollisionPointRec(mousePosition, staticBox.object)) {
				// Select the static box to drag.
				selectedFurniture = &staticBox;
				draggedFurniture = &staticBox;
			}
			// If the mouse is not inside the static box, check the new box.
			else if (CheckCollisionPointRec(mousePosition, newBox.object)) {
				selectedFurniture = &newBox;
				draggedFurniture = &newBox;
			}
			else {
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
			draggedFurniture->hitbox.x = draggedFurniture->object.x - (draggedFurniture->object.width / 12);
			draggedFurniture->hitbox.y = draggedFurniture->object.y - (draggedFurniture->object.height / 12);
		}

		// Check if the left mouse button was released.
		if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
			// Stop dragging
			draggedFurniture = nullptr;
		}

		newBox.ScreenLimit(screenUpperLimit);
		staticBox.ScreenLimit(screenUpperLimit);

		COLLISION::info(newBox, staticBox, screenUpperLimit);
		
	}
	void render() override
	{
		ClearBackground(RAYWHITE);

		DrawText(TextFormat("Selected rotation: %.0f degrees", selectedFurniture != nullptr ? selectedFurniture->rotation : 0.0f), 10, 10, 20, BLACK);
		DrawText("Welcome to Perfect Layout!", 200, 200, 20, LIGHTGRAY);
		DrawRectanglePro(staticBox.object,
			{ staticBox.object.width / 2.0f, staticBox.object.height / 2.0f },
			staticBox.rotation, GOLD);
		DrawRectangleLinesEx(staticBox.hitbox, 1, GOLD);

		DrawRectanglePro(newBox.object,
			{ newBox.object.width / 2.0f, newBox.object.height / 2.0f },
			newBox.rotation, BLUE);
		DrawRectangleLinesEx(newBox.hitbox, 1, BLUE);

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
#endif