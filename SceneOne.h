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

		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
			if (CheckCollisionPointRec(mousePosition, staticBox.object)) {
				draggedFurniture = &staticBox;
			}
			else if (CheckCollisionPointRec(mousePosition, newBox.object)) {
				draggedFurniture = &newBox;
			}

			if (draggedFurniture != nullptr) {
				dragOffset = {
					mousePosition.x - draggedFurniture->object.x,
					mousePosition.y - draggedFurniture->object.y
				};
			}
		}

		if (draggedFurniture != nullptr && IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
			draggedFurniture->object.x = mousePosition.x - dragOffset.x;
			draggedFurniture->object.y = mousePosition.y - dragOffset.y;
			draggedFurniture->hitbox.x = draggedFurniture->object.x - (draggedFurniture->object.width / 12);
			draggedFurniture->hitbox.y = draggedFurniture->object.y - (draggedFurniture->object.height / 12);
		}

		if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
			draggedFurniture = nullptr;
		}

		newBox.ScreenLimit(screenUpperLimit);
		staticBox.ScreenLimit(screenUpperLimit);

		COLLISION::info(newBox, staticBox, screenUpperLimit);
		
	}
	void render() override
	{
		ClearBackground(RAYWHITE);


		DrawText("Welcome to Perfect Layout!", 200, 200, 20, LIGHTGRAY);
		DrawRectangleRec(staticBox.object, GOLD);
		DrawRectangleLinesEx(staticBox.hitbox, 1, GOLD);

		DrawRectangleRec(newBox.object, BLUE);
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

